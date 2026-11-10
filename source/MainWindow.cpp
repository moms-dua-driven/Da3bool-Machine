#include "../Headers/MainWindow.h"

#include <QAbstractItemView>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFont>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QSplitter>
#include <QStatusBar>
#include <QStringList>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QToolBar>
#include <QVBoxLayout>

#include <cctype>
#include <iterator>
#include <stdexcept>

namespace {
QTableWidgetItem *makeItem(const QString &text, bool editable = false) {
  auto *item = new QTableWidgetItem(text);
  item->setTextAlignment(Qt::AlignCenter);
  if (!editable) {
    item->setFlags(item->flags() & ~Qt::ItemIsEditable);
  }
  return item;
}
}

MainWindow::MainWindow(Machine &machine, QWidget *parent)
    : QMainWindow(parent), machine(machine) {
  setWindowTitle("Da3bool Machine");
  resize(1400, 900);
  buildUi();
  refresh();
}

QString MainWindow::hexValue(int value, int width) {
  return QString("%1").arg(value, width, 16, QLatin1Char('0')).toUpper();
}

QString MainWindow::displayScreenOutput(const std::string &output) {
  QString display;
  for (const unsigned char byte : output) {
    if (byte == '\n' || byte == '\r' || byte == '\t') {
      display += QChar(byte);
    } else if (std::isprint(byte)) {
      display += QChar(byte);
    } else {
      display += QString::number(byte);
    }
  }
  return display;
}

int MainWindow::parseHex(const QString &value, int maximum) {
  bool ok = false;
  const int parsed = value.trimmed().toInt(&ok, 16);
  if (!ok || parsed < 0 || parsed > maximum) {
    throw std::out_of_range("Value is outside the valid hexadecimal range");
  }
  return parsed;
}

void MainWindow::buildUi() {
  auto *toolbar = addToolBar("Execution");
  toolbar->setMovable(false);
  auto *loadAction = toolbar->addAction("Load program");
  auto *stepAction = toolbar->addAction("Step");
  auto *runAction = toolbar->addAction("Run");
  auto *resetAction = toolbar->addAction("Reset");
  toolbar->addSeparator();
  auto *helpAction = toolbar->addAction("Help");
  auto *aboutAction = toolbar->addAction("About");

  connect(loadAction, &QAction::triggered, this, &MainWindow::loadProgram);
  connect(stepAction, &QAction::triggered, this, &MainWindow::step);
  connect(runAction, &QAction::triggered, this, &MainWindow::runProgram);
  connect(resetAction, &QAction::triggered, this, &MainWindow::resetMachine);
  connect(helpAction, &QAction::triggered, this, &MainWindow::showHelp);
  connect(aboutAction, &QAction::triggered, this, [this] {
    QMessageBox::about(this, "Da3bool Machine",
                       "A compact visual emulator for the Da3bool machine.");
  });

  auto *central = new QWidget(this);
  auto *root = new QVBoxLayout(central);
  root->setContentsMargins(14, 10, 14, 10);
  root->setSpacing(7);

  auto *title = new QLabel("Da3bool Machine");
  title->setObjectName("title");
  auto *subtitle = new QLabel("A focused workspace for loading, inspecting and executing programs");
  subtitle->setObjectName("subtitle");
  title->setMaximumHeight(34);
  subtitle->setMaximumHeight(20);
  root->addWidget(title);
  root->addWidget(subtitle);

  auto *loader = new QGroupBox("Program");
  auto *loaderLayout = new QGridLayout(loader);
  loaderLayout->setContentsMargins(8, 8, 8, 8);
  loaderLayout->setVerticalSpacing(4);
  filePath = new QLineEdit;
  filePath->setPlaceholderText("Choose a hexadecimal program file...");
  auto *browse = new QPushButton("Browse");
  auto *typeInstructions = new QPushButton("Type instructions");
  startAddress = new QSpinBox;
  programCounter = new QSpinBox;
  for (auto *spin : {startAddress, programCounter}) {
    spin->setRange(0, 254);
    spin->setDisplayIntegerBase(16);
    spin->setPrefix("0x");
  }
  loaderLayout->addWidget(new QLabel("Program file"), 0, 0);
  loaderLayout->addWidget(filePath, 0, 1);
  loaderLayout->addWidget(browse, 0, 2);
  loaderLayout->addWidget(new QLabel("Load at"), 1, 0);
  loaderLayout->addWidget(startAddress, 1, 1);
  loaderLayout->addWidget(new QLabel("Program counter"), 1, 2);
  loaderLayout->addWidget(programCounter, 1, 3);
  typedProgram = new QPlainTextEdit(this);
  typedProgram->setVisible(false);
  loaderLayout->addWidget(new QLabel("Instructions"), 2, 0);
  loaderLayout->addWidget(typeInstructions, 2, 1, 1, 3);
  root->addWidget(loader);
  connect(browse, &QPushButton::clicked, this, [this] {
    const QString file = QFileDialog::getOpenFileName(this, "Open program", QString(),
                                                       "Program files (*.txt);;All files (*)");
    if (!file.isEmpty()) filePath->setText(file);
  });
  connect(typeInstructions, &QPushButton::clicked, this, [this] {
    QDialog dialog(this);
    dialog.setWindowTitle("Type instructions");
    dialog.resize(520, 300);

    auto *layout = new QVBoxLayout(&dialog);
    auto *help = new QLabel(
        "Enter one 4-digit hexadecimal instruction per line, or separate them with spaces.");
    help->setWordWrap(true);
    layout->addWidget(help);

    auto *editor = new QPlainTextEdit(&dialog);
    editor->setPlaceholderText("2119\n220A\n23FF\nC000");
    editor->setPlainText(typedProgram->toPlainText());
    layout->addWidget(editor, 1);

    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    buttons->button(QDialogButtonBox::Ok)->setText("Load instructions");
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
      typedProgram->setPlainText(editor->toPlainText());
      loadTypedProgram();
    }
  });

  auto *state = new QGroupBox("CPU state");
  auto *stateLayout = new QHBoxLayout(state);
  stateLayout->setContentsMargins(8, 7, 8, 7);
  pcValue = new QLabel;
  irValue = new QLabel;
  statusValue = new QLabel;
  for (auto *label : {pcValue, irValue, statusValue}) {
    label->setObjectName("stateValue");
    stateLayout->addWidget(label);
  }
  stateLayout->addStretch();
  root->addWidget(state);

  memoryTable = new QTableWidget(16, 16);
  memoryTable->setObjectName("memoryTable");
  memoryTable->setEditTriggers(QAbstractItemView::DoubleClicked |
                               QAbstractItemView::EditKeyPressed);
  memoryTable->setSelectionMode(QAbstractItemView::SingleSelection);
  memoryTable->setHorizontalHeaderLabels(
      {"0", "1", "2", "3", "4", "5", "6", "7",
       "8", "9", "A", "B", "C", "D", "E", "F"});
  QStringList rows;
  for (int i = 0; i < 16; ++i) rows << hexValue(i * 16, 2);
  memoryTable->setVerticalHeaderLabels(rows);
  memoryTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
  memoryTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
  memoryTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  memoryTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  memoryTable->setFont(QFont("Consolas", 9));
  memoryTable->verticalHeader()->setDefaultSectionSize(22);
  memoryTable->horizontalHeader()->setDefaultSectionSize(40);
  memoryTable->verticalHeader()->setMinimumSectionSize(22);
  memoryTable->horizontalHeader()->setMinimumSectionSize(32);
  connect(memoryTable, &QTableWidget::cellChanged, this, &MainWindow::editMemoryCell);

  registerTable = new QTableWidget(16, 2);
  registerTable->setObjectName("registerTable");
  registerTable->setHorizontalHeaderLabels({"Register", "Value"});
  registerTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
  registerTable->verticalHeader()->setVisible(false);
  registerTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  registerTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  registerTable->setFont(QFont("Consolas", 9));
  registerTable->verticalHeader()->setDefaultSectionSize(22);
  registerTable->horizontalHeader()->setDefaultSectionSize(70);
  registerTable->verticalHeader()->setMinimumSectionSize(22);
  connect(registerTable, &QTableWidget::cellChanged, this, &MainWindow::editRegisterCell);

  auto *memoryBox = new QGroupBox("Memory · 256 bytes");
  auto *memoryLayout = new QVBoxLayout(memoryBox);
  memoryLayout->setContentsMargins(5, 8, 5, 5);
  memoryLayout->addWidget(memoryTable);
  auto *registerBox = new QGroupBox("Registers · 16 bytes");
  auto *registerLayout = new QVBoxLayout(registerBox);
  registerLayout->setContentsMargins(5, 8, 5, 5);
  registerLayout->addWidget(registerTable);

  auto *tables = new QSplitter(Qt::Horizontal);
  tables->addWidget(memoryBox);
  tables->addWidget(registerBox);
  tables->setStretchFactor(0, 4);
  tables->setStretchFactor(1, 1);

  auto *screenBox = new QGroupBox("Screen output");
  auto *screenLayout = new QVBoxLayout(screenBox);
  screenLayout->setContentsMargins(5, 8, 5, 5);
  screenOutput = new QPlainTextEdit;
  screenOutput->setMaximumHeight(70);
  screenOutput->setReadOnly(true);
  screenOutput->setPlaceholderText("Program output will appear here...");
  screenLayout->addWidget(screenOutput);

  auto *workspace = new QSplitter(Qt::Vertical);
  workspace->addWidget(tables);
  workspace->addWidget(screenBox);
  workspace->setStretchFactor(0, 1);
  workspace->setStretchFactor(1, 0);
  workspace->setSizes({680, 80});
  root->addWidget(workspace, 1);
  setCentralWidget(central);
  statusBar()->showMessage("Ready");

  setStyleSheet(R"(
    QWidget { background: #10151f; color: #e7edf7; font-size: 13px; }
    QMainWindow { background: #10151f; }
    QToolBar { background: #182130; border: 0; padding: 4px 10px; spacing: 5px; }
    QToolButton, QPushButton { background: #253248; border: 1px solid #35445e; border-radius: 6px; padding: 5px 10px; }
    QToolButton:hover, QPushButton:hover { background: #315b91; border-color: #4a8bd0; }
    QGroupBox { border: 1px solid #27364d; border-radius: 8px; margin-top: 9px; padding: 7px; font-weight: 600; }
    QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; color: #8fb9e8; }
    QLineEdit, QSpinBox, QPlainTextEdit { background: #0c111a; border: 1px solid #2d3d56; border-radius: 5px; padding: 4px; }
    QTableWidget { background: #0c111a; alternate-background-color: #111a28; gridline-color: #27364d; border: 1px solid #27364d; }
    QTableWidget::item:selected { background: #275b91; }
    QHeaderView::section { background: #1b2739; color: #9fc5ef; padding: 2px; border: 0; }
    #title { font-size: 22px; font-weight: 700; color: #f3f7ff; }
    #subtitle { color: #8392a8; margin-bottom: 4px; }
    #stateValue { background: #182638; border: 1px solid #2b4566; border-radius: 6px; padding: 5px 12px; color: #9ed1ff; font-weight: 600; }
  )");
}

void MainWindow::loadProgram() {
  try {
    if (filePath->text().isEmpty()) throw std::runtime_error("Choose a program file first");
    std::string path = filePath->text().toStdString();
    machine.loadProgram(path, startAddress->value());
    machine.getCpu().startAt(programCounter->value());
    currentInstructionAddress = -1;
    statusBar()->showMessage("Program loaded successfully");
    refresh();
  } catch (const std::exception &error) {
    showError(QString::fromUtf8(error.what()));
  }
}

void MainWindow::loadTypedProgram() {
  try {
    const QStringList tokens = typedProgram->toPlainText()
                                   .split(QRegularExpression("\\s+"),
                                          Qt::SkipEmptyParts);
    if (tokens.isEmpty()) {
      throw std::runtime_error("Type at least one hexadecimal instruction");
    }

    const int address = startAddress->value();
    if (address + tokens.size() * 2 > 0xFF) {
      throw std::out_of_range("Typed program does not fit in memory");
    }

    int currentAddress = address;
    for (const QString &token : tokens) {
      if (token.size() != 4) {
        throw std::invalid_argument("Each instruction must contain 4 hexadecimal digits");
      }
      const int instruction = parseHex(token, 0xFFFF);
      if (instruction < 0x1000 || instruction > 0xC000) {
        throw std::invalid_argument("Instruction must be between 1000 and C000");
      }
      machine.getMemory().write(currentAddress++,
                                static_cast<uint8_t>((instruction >> 8) & 0xFF));
      machine.getMemory().write(currentAddress++,
                                static_cast<uint8_t>(instruction & 0xFF));
    }

    machine.getCpu().startAt(programCounter->value());
    currentInstructionAddress = -1;
    statusBar()->showMessage(QString::number(tokens.size()) +
                             " instruction(s) loaded successfully");
    refresh();
  } catch (const std::exception &error) {
    showError(QString::fromUtf8(error.what()));
  }
}

void MainWindow::step() {
  try {
    if (CPU::isHalted()) {
      statusBar()->showMessage("CPU is halted; reset the machine to run again");
      return;
    }
    currentInstructionAddress = machine.getCpu().getPc();
    machine.step();
    refresh();
  } catch (const std::exception &error) {
    showError(QString::fromUtf8(error.what()));
  }
}

void MainWindow::runProgram() {
  try {
    machine.runAll(1000000);
    currentInstructionAddress = machine.getCpu().getPc() - 2;
    refresh();
    statusBar()->showMessage(CPU::isHalted() ? "Program halted" : "Execution limit reached");
  } catch (const std::exception &error) {
    showError(QString::fromUtf8(error.what()));
  }
}

void MainWindow::resetMachine() {
  machine.reset();
  currentInstructionAddress = -1;
  refresh();
  statusBar()->showMessage("Machine reset");
}

void MainWindow::showHelp() {
  if (helpDialog) {
    helpDialog->show();
    helpDialog->raise();
    helpDialog->activateWindow();
    return;
  }

  helpDialog = new QDialog(this);
  helpDialog->setWindowTitle("Help · Instruction set");
  helpDialog->setWindowModality(Qt::NonModal);
  helpDialog->setSizeGripEnabled(true);
  helpDialog->resize(620, 560);

  auto *layout = new QVBoxLayout(helpDialog);
  auto *group = new QGroupBox("List of Instructions");
  auto *grid = new QGridLayout(group);
  grid->setContentsMargins(10, 16, 10, 10);
  grid->setHorizontalSpacing(8);
  grid->setVerticalSpacing(6);

  struct HelpRow {
    const char *opcode;
    const char *description;
  };
  static constexpr HelpRow rows[] = {
      {"1RXY", "Load content of memory cell \"XY\" into register \"R\""},
      {"2RXY", "Load \"XY\" into register \"R\""},
      {"3RXY",
       "Copy content of register \"R\" into memory cell \"XY\", or 3RFF for "
       "writing to screen"},
      {"40RS", "Copy content of register \"R\" into register \"S\""},
      {"5RST",
       "Add contents of registers \"S\" and \"T\" and store them in two's "
       "complement notation into register \"R\""},
      {"6RST",
       "Add contents of registers \"S\" and \"T\" and store them in floating "
       "point notation into register \"R\""},
      {"7RST",
       "Bitwise OR the contents of registers \"S\" and \"T\" and store them in "
       "register \"R\""},
      {"8RST",
       "Bitwise AND the contents of registers \"S\" and \"T\" and store them "
       "in register \"R\""},
      {"9RST",
       "Bitwise XOR the contents of registers \"S\" and \"T\" and store them "
       "in register \"R\""},
      {"AR0X", "Rotate the content of register \"R\" cyclically right \"X\" "
                "steps"},
      {"BRXY",
       "Jump to instruction in memory cell \"XY\" if the contents of registers "
       "\"R\" and \"0\" are equal"},
      {"C000", "Halt execution"},
  };

  for (int row = 0; row < static_cast<int>(std::size(rows)); ++row) {
    auto *opcodeLabel = new QLabel(QString::fromLatin1(rows[row].opcode), group);
    opcodeLabel->setFont(QFont("Consolas", 11, QFont::Bold));
    opcodeLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    opcodeLabel->setFixedWidth(70);

    auto *description = new QLineEdit(QString::fromLatin1(rows[row].description), group);
    description->setReadOnly(true);
    description->setFocusPolicy(Qt::NoFocus);
    description->setFont(QFont("Consolas", 10));

    grid->addWidget(opcodeLabel, row, 0);
    grid->addWidget(description, row, 1);
  }
  grid->setColumnStretch(1, 1);

  layout->addWidget(group);

  helpDialog->show();
}

void MainWindow::refresh() {
  pcValue->setText("PC  0x" + hexValue(machine.getCpu().getPc(), 4));
  irValue->setText("IR  0x" + hexValue(machine.getCpu().getIr(), 4));
  statusValue->setText(CPU::isHalted() ? "HALTED" : "READY");
  refreshMemory();
  refreshRegisters();
  screenOutput->setPlainText(displayScreenOutput(machine.getScreen().getContent()));
}

void MainWindow::refreshMemory() {
  QSignalBlocker blocker(memoryTable);
  for (int address = 0; address < 256; ++address) {
    memoryTable->setItem(address / 16, address % 16,
                         makeItem(hexValue(machine.getMemory().read(address), 2), true));
    if (address == currentInstructionAddress ||
        address == currentInstructionAddress + 1) {
      memoryTable->item(address / 16, address % 16)
          ->setBackground(QColor("#245d8f"));
      memoryTable->item(address / 16, address % 16)
          ->setForeground(QColor("#ffffff"));
    }
  }
}

void MainWindow::refreshRegisters() {
  QSignalBlocker blocker(registerTable);
  for (int index = 0; index < 16; ++index) {
    registerTable->setItem(index, 0, makeItem("R" + hexValue(index, 1)));
    registerTable->setItem(index, 1,
                           makeItem(hexValue(machine.getCpu().getRegisters().read(index), 2), true));
  }
}

void MainWindow::editMemoryCell(int row, int column) {
  try {
    const int address = row * 16 + column;
    const int value = parseHex(memoryTable->item(row, column)->text(), 0xFF);
    machine.getMemory().write(address, static_cast<uint8_t>(value));
    refreshMemory();
    statusBar()->showMessage("Memory[0x" + hexValue(address, 2) + "] updated");
  } catch (const std::exception &error) {
    showError(QString::fromUtf8(error.what()));
    refreshMemory();
  }
}

void MainWindow::editRegisterCell(int row, int column) {
  if (column != 1) return;
  try {
    const int value = parseHex(registerTable->item(row, column)->text(), 0xFF);
    machine.getCpu().getRegisters().write(row, static_cast<uint8_t>(value));
    refreshRegisters();
    statusBar()->showMessage("Register R" + hexValue(row, 1) + " updated");
  } catch (const std::exception &error) {
    showError(QString::fromUtf8(error.what()));
    refreshRegisters();
  }
}

void MainWindow::showError(const QString &message) {
  statusBar()->showMessage(message);
  QMessageBox::critical(this, "Operation failed", message);
}
