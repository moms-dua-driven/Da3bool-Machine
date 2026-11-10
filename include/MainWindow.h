#pragma once

#include "Machine.h"

#include <QMainWindow>

class QDialog;
class QLabel;
class QLineEdit;
class QSpinBox;
class QTableWidget;
class QPlainTextEdit;

class MainWindow final : public QMainWindow {
  Q_OBJECT

  public:
    explicit MainWindow(Machine &machine, QWidget *parent = nullptr);

  private slots:
    void loadProgram();
    void loadTypedProgram();
    void step();
    void runProgram();
    void resetMachine();
    void showHelp();
    void editMemoryCell(int row, int column);
    void editRegisterCell(int row, int column);

  private:
    void buildUi();
    void refresh();
    void refreshMemory();
    void refreshRegisters();
    void showError(const QString &message);
    static int parseHex(const QString &value, int maximum);
    static QString hexValue(int value, int width);
    static QString displayScreenOutput(const std::string &output);

    Machine &machine;
    QLineEdit *filePath = nullptr;
    QPlainTextEdit *typedProgram = nullptr;
    QSpinBox *startAddress = nullptr;
    QSpinBox *programCounter = nullptr;
    QTableWidget *memoryTable = nullptr;
    QTableWidget *registerTable = nullptr;
    QPlainTextEdit *screenOutput = nullptr;
    QDialog *helpDialog = nullptr;
    QLabel *pcValue = nullptr;
    QLabel *irValue = nullptr;
    QLabel *statusValue = nullptr;
    int currentInstructionAddress = -1;
};
