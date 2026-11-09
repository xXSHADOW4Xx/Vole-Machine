#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include "CPU.h"
#include "ALU.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void loadProgram();
    void stepInstruction();
    void runAllInstructions();
    void resetMachine();
    void overWriteMemory();
    void overWriteRegister();

private:
    CPU cpu;
    ALU alu;
    bool programLoaded;

    QTableWidget *memoryTable;
    QTableWidget *registerTable;
    QTextEdit *screenOutput;

    QLabel *pcLabel;
    QLabel *irLabel;
    QLabel *statusLabel;

    QPushButton *loadButton;
    QPushButton *stepButton;
    QPushButton *runButton;
    QPushButton *resetButton;

    void setupUI();
    void updateGUI();
};

#endif // MAINWINDOW_H