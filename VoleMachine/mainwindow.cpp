#include "mainwindow.h"
#include <QVBoxLayout>
#include <QInputDialog>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QHeaderView>
#include <QTextStream>
#include <fstream>
#include <sstream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), programLoaded(false)
{
    setupUI();
    updateGUI();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    QVBoxLayout *leftLayout = new QVBoxLayout();
    leftLayout->addWidget(new QLabel("<b>Memory (00 - FF)</b>", this));

    memoryTable = new QTableWidget(16, 16, this);
    memoryTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    QStringList headers;
    for(int i = 0; i < 16; ++i) headers << QString::number(i, 16).toUpper();
    memoryTable->setHorizontalHeaderLabels(headers);
    memoryTable->setVerticalHeaderLabels(headers);
    // make the 16 columns fit the window so columns A-F are visible without scrolling
    memoryTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    leftLayout->addWidget(memoryTable);

    mainLayout->addLayout(leftLayout, 2);

    QVBoxLayout *rightLayout = new QVBoxLayout();

    QGridLayout *infoLayout = new QGridLayout();
    pcLabel = new QLabel("PC: 00", this);
    irLabel = new QLabel("IR: 0000", this);
    statusLabel = new QLabel("Status: Ready", this);

    infoLayout->addWidget(pcLabel, 0, 0);
    infoLayout->addWidget(irLabel, 0, 1);
    infoLayout->addWidget(statusLabel, 1, 0, 1, 2);
    rightLayout->addLayout(infoLayout);

    rightLayout->addWidget(new QLabel("<b>Registers</b>", this));
    registerTable = new QTableWidget(16, 2, this);
    registerTable->setHorizontalHeaderLabels({"Register", "Value"});
    registerTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    registerTable->verticalHeader()->setVisible(false);   // the row numbers 1..16 were misleading (R0 is row 1)
    registerTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);   // show all 16 registers
    registerTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    for(int i = 0; i < 16; ++i) {
        registerTable->setItem(i, 0, new QTableWidgetItem("R" + QString::number(i, 16).toUpper()));
        registerTable->setItem(i, 1, new QTableWidgetItem("00"));
    }
    rightLayout->addWidget(registerTable);

    rightLayout->addWidget(new QLabel("<b>Screen / Output</b>", this));
    screenOutput = new QTextEdit(this);
    screenOutput->setReadOnly(true);
    rightLayout->addWidget(screenOutput);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    loadButton = new QPushButton("Load Program", this);
    stepButton = new QPushButton("Step", this);
    runButton = new QPushButton("Run All", this);
    resetButton = new QPushButton("Reset", this);

    QPushButton *editRegButton = new QPushButton("Edit Register", this);
    QPushButton *editMemButton = new QPushButton("Edit Memory", this);

    btnLayout->addWidget(loadButton);
    btnLayout->addWidget(stepButton);
    btnLayout->addWidget(runButton);
    btnLayout->addWidget(resetButton);
    btnLayout->addWidget(editRegButton);
    btnLayout->addWidget(editMemButton);
    rightLayout->addLayout(btnLayout);

    mainLayout->addLayout(rightLayout, 1);

    setCentralWidget(centralWidget);

    // ---------- Theme: black / dark navy / blue / light blue ----------
    pcLabel->setObjectName("infoLabel");
    irLabel->setObjectName("infoLabel");
    statusLabel->setObjectName("statusLabel");

    setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #000000;
            color: #f2f2f2;
            font-size: 14px;
        }
        QLabel {
            background: transparent;
            color: #ffffff;
            font-size: 15px;
        }
        QLabel#infoLabel {
            color: #3aa0ff;
            font-family: 'Cascadia Mono', Consolas, 'Courier New', monospace;
            font-size: 20px;
            font-weight: bold;
        }
        QLabel#statusLabel {
            background-color: #0a0d14;
            border-left: 4px solid #0a6cff;
            border-radius: 6px;
            padding: 6px 10px;
            color: #e6edf7;
            font-size: 14px;
        }

        QTableWidget {
            background-color: #070a10;
            gridline-color: #151b28;
            border: 1px solid #1a2236;
            border-radius: 10px;
            font-family: 'Cascadia Mono', Consolas, 'Courier New', monospace;
            font-size: 15px;
        }
        QTableWidget::item {
            padding: 2px;
        }
        QTableWidget::item:selected {
            background-color: #0a5bd6;
            color: #ffffff;
        }
        QHeaderView::section {
            background-color: #0b1220;
            color: #5ab0ff;
            border: 1px solid #151b28;
            padding: 4px;
            font-weight: bold;
        }
        QTableCornerButton::section {
            background-color: #0b1220;
            border: 1px solid #151b28;
        }

        QTextEdit {
            background-color: #000000;
            color: #4db2ff;
            border: 1px solid #0a4fbf;
            border-radius: 10px;
            padding: 8px;
            font-family: 'Cascadia Mono', Consolas, 'Courier New', monospace;
            font-size: 18px;
        }

        QPushButton {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #0b2a6f, stop:1 #0a84ff);
            color: #ffffff;
            border: none;
            border-radius: 18px;
            padding: 9px 20px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #0f3a94, stop:1 #3aa0ff);
        }
        QPushButton:pressed {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #081f52, stop:1 #0a6cff);
        }
        QPushButton:disabled {
            background-color: #0b0f18;
            color: #3a4558;
        }

        QLineEdit {
            background-color: #0a0d14;
            color: #f2f2f2;
            border: 1px solid #0a6cff;
            border-radius: 6px;
            padding: 4px;
        }

        QScrollBar:vertical {
            background: #000000;
            width: 12px;
        }
        QScrollBar::handle:vertical {
            background: #1b2a4a;
            border-radius: 5px;
            min-height: 24px;
        }
        QScrollBar:horizontal {
            background: #000000;
            height: 12px;
        }
        QScrollBar::handle:horizontal {
            background: #1b2a4a;
            border-radius: 5px;
            min-width: 24px;
        }
        QScrollBar::add-line, QScrollBar::sub-line {
            width: 0px;
            height: 0px;
        }
    )");

    this->showMaximized();
    setWindowTitle("Vole Machine Simulator - GUI");

    connect(loadButton, &QPushButton::clicked, this, &MainWindow::loadProgram);
    connect(stepButton, &QPushButton::clicked, this, &MainWindow::stepInstruction);
    connect(runButton, &QPushButton::clicked, this, &MainWindow::runAllInstructions);
    connect(resetButton, &QPushButton::clicked, this, &MainWindow::resetMachine);
    connect(editRegButton, &QPushButton::clicked, this, &MainWindow::overWriteRegister);
    connect(editMemButton, &QPushButton::clicked, this, &MainWindow::overWriteMemory);
}

void MainWindow::updateGUI()
{
    // The next instruction to run (2 bytes at PC) is highlighted in the memory table
    int nextPC = -1;
    if(programLoaded && !cpu.isHalted() && cpu.getPC() <= 254) {
        nextPC = cpu.getPC();
    }

    for(int row = 0; row < 16; ++row) {
        for(int col = 0; col < 16; ++col) {
            int addr = row * 16 + col;
            string val = cpu.mem().Get(addr);
            QTableWidgetItem *item = memoryTable->item(row, col);
            if(!item) {
                item = new QTableWidgetItem(QString::fromStdString(val));
                item->setTextAlignment(Qt::AlignCenter);
                memoryTable->setItem(row, col, item);
            } else {
                item->setText(QString::fromStdString(val));
            }

            bool isNext = (nextPC >= 0 && (addr == nextPC || addr == nextPC + 1));
            if(isNext) {
                item->setBackground(QBrush(QColor("#0a6cff")));
                item->setForeground(QBrush(QColor("#ffffff")));
            } else {
                item->setBackground(QBrush());
                // empty cells are dim, cells with data are light blue
                item->setForeground(QBrush(QColor(val == "00" ? "#3a4558" : "#cfe6ff")));
            }
        }
    }

    for(int i = 0; i < 16; ++i) {
        string regVal = cpu.regg().Get_Specific_Reg(i);
        QTableWidgetItem *regItem = registerTable->item(i, 1);
        regItem->setText(QString::fromStdString(regVal));
        regItem->setForeground(QBrush(QColor(regVal == "00" ? "#3a4558" : "#cfe6ff")));
    }

    int pc = cpu.getPC();
    QString pcStr = (pc > 255) ? "100" : QString::number(pc, 16).toUpper().rightJustified(2, '0');
    pcLabel->setText("PC: " + pcStr);
    irLabel->setText("IR: " + QString::fromStdString(cpu.getIR()));

    // Screen: show the hex values and the same values as text
    vector<string> out = cpu.getScreen();
    QString hexLine = "";
    QString textLine = "";
    for(size_t i = 0; i < out.size(); ++i) {
        hexLine += QString::fromStdString(out[i]) + " ";
        int code = alu.hexToDec(out[i]);
        if(code >= 32 && code < 127) {
            textLine += QChar(code);
        }
    }
    screenOutput->setPlainText("Hex:  " + hexLine + "\nText: " + textLine);

    // Status
    if(cpu.isHalted()) {
        if(cpu.getError() != "") {
            statusLabel->setText("Status: Halted with Error - " + QString::fromStdString(cpu.getError()));
        } else {
            statusLabel->setText("Status: Program Finished (HALT)");
        }
    } else if(programLoaded) {
        statusLabel->setText("Status: Ready to run");
    } else {
        statusLabel->setText("Status: No program loaded");
    }

    // Run / Step work only when a program is loaded and has not halted yet
    bool canRun = programLoaded && !cpu.isHalted();
    stepButton->setEnabled(canRun);
    runButton->setEnabled(canRun);
}

void MainWindow::loadProgram()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Open Program File", "", "Text Files (*.txt);;All Files (*.*)");
    if(fileName.isEmpty()) return;

    ifstream file(fileName.toStdString());
    if(!file.is_open()) {
        QMessageBox::critical(this, "Error", "Failed to open file.");
        return;
    }

    // Ask for the start address (the assignment says: an even number, less than FF)
    bool ok;
    QString startText = QInputDialog::getText(this, "Start Address",
                                              "Enter the start address in hex (even number, 00 to FE):",
                                              QLineEdit::Normal, "00", &ok);
    if(!ok) return;

    if(startText.size() < 1 || startText.size() > 2 || !alu.isValidHexadecimal(startText.toStdString())) {
        QMessageBox::warning(this, "Error", "Invalid address");
        return;
    }
    int start = alu.hexToDec(startText.toStdString());
    if(start % 2 != 0 || start > 254) {
        QMessageBox::warning(this, "Error", "The start address must be an even number less than FF");
        return;
    }

    // Read the whole file and check every token before touching memory
    vector<string> bytes;
    string line;
    while(getline(file, line)) {
        size_t firstNonSpace = line.find_first_not_of(" \t\r\n");
        if(firstNonSpace == string::npos || line[firstNonSpace] == ';') continue;
        size_t commentPos = line.find(';');
        if(commentPos != string::npos) line = line.substr(0, commentPos);

        stringstream ss(line);
        string token;
        while(ss >> token) {
            if((token.size() != 2 && token.size() != 4) || !alu.isValidHexadecimal(token)) {
                QMessageBox::warning(this, "Error",
                                     "Invalid token \"" + QString::fromStdString(token) + "\" in the file.\n"
                                                                                          "Each token must be 2 or 4 hex digits.");
                return;
            }
            if(token.size() == 4) {
                bytes.push_back(alu.toUpper(token.substr(0, 2)));
                bytes.push_back(alu.toUpper(token.substr(2, 2)));
            } else {
                bytes.push_back(alu.toUpper(token));
            }
        }
    }

    if(bytes.empty() || bytes.size() % 2 != 0) {
        QMessageBox::warning(this, "Warning", "Invalid file format or odd number of bytes.");
        return;
    }
    if(start + int(bytes.size()) > 256) {
        QMessageBox::warning(this, "Error", "The program does not fit in memory from this address.");
        return;
    }

    for(size_t i = 0; i < bytes.size(); ++i) {
        cpu.mem().Set(start + int(i), bytes[i]);
    }

    cpu.reset(start);       // PC = start address, IR and screen cleared, halted = false
    programLoaded = true;
    updateGUI();
    QMessageBox::information(this, "Success", "Program loaded successfully!");
}

void MainWindow::stepInstruction()
{
    if(!programLoaded) {
        QMessageBox::warning(this, "Warning", "Please load a program first.");
        return;
    }
    if(cpu.isHalted()) {
        QMessageBox::information(this, "Info", "Program is already halted.");
        return;
    }

    cpu.step();
    updateGUI();
}

void MainWindow::runAllInstructions()
{
    if(!programLoaded) {
        QMessageBox::warning(this, "Warning", "Please load a program first.");
        return;
    }

    if(cpu.isHalted()) {
        QMessageBox::information(this, "Info", "Program is already halted.");
        return;
    }

    int steps = 0;
    while(!cpu.isHalted() && steps < 1000) {
        cpu.step();
        steps++;
    }
    updateGUI();

    if(!cpu.isHalted()) {
        statusLabel->setText("Status: Stopped after 1000 steps (maybe an endless loop)");
    }
}

void MainWindow::resetMachine()
{
    cpu.reset(0);

    for(int i = 0; i < 256; ++i) {
        cpu.mem().Set(i, "00");
    }

    for(int i = 0; i < 16; ++i) {
        cpu.regg().Set_reg(i, "00");
    }

    programLoaded = false;

    updateGUI();

    QMessageBox::information(this, "Reset", "Machine has been reset successfully!");
}

void MainWindow::overWriteRegister()
{
    bool ok;

    QString indexText = QInputDialog::getText(this, "Overwrite Register", "Enter the register number in hex (0 to F):", QLineEdit::Normal, "", &ok);
    if (!ok || indexText.isEmpty()) return;

    if (indexText.size() != 1 || !alu.isValidHexadecimal(indexText.toStdString())) {
        QMessageBox::warning(this, "Error", "Invalid register number");
        return;
    }

    QString valueText = QInputDialog::getText(this, "Overwrite Register", "Enter the new value (2 hex digits):", QLineEdit::Normal, "", &ok);
    if (!ok || valueText.isEmpty()) return;

    if (valueText.size() != 2 || !alu.isValidHexadecimal(valueText.toStdString())) {
        QMessageBox::warning(this, "Error", "Invalid value");
        return;
    }


    cpu.regg().Set_reg(alu.hexToDec(indexText.toStdString()), alu.toUpper(valueText.toStdString()));


    updateGUI();
    QMessageBox::information(this, "Success", "Register updated");
}

void MainWindow::overWriteMemory()
{
    bool ok;

    QString addressText = QInputDialog::getText(this, "Overwrite Memory", "Enter the memory address in hex (00 to FF):", QLineEdit::Normal, "", &ok);
    if (!ok || addressText.isEmpty()) return;

    if (addressText.size() > 2 || !alu.isValidHexadecimal(addressText.toStdString())) {
        QMessageBox::warning(this, "Error", "Invalid address");
        return;
    }

    QString valueText = QInputDialog::getText(this, "Overwrite Memory", "Enter the new value (2 hex digits):", QLineEdit::Normal, "", &ok);
    if (!ok || valueText.isEmpty()) return;

    if (valueText.size() != 2 || !alu.isValidHexadecimal(valueText.toStdString())) {
        QMessageBox::warning(this, "Error", "Invalid value");
        return;
    }


    cpu.mem().Set(alu.hexToDec(addressText.toStdString()), alu.toUpper(valueText.toStdString()));


    updateGUI();
    QMessageBox::information(this, "Success", "Memory cell updated");
}