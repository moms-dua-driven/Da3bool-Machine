#include "../Headers/MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[]) {
  QApplication application(argc, argv);
  Machine machine;
  MainWindow window(machine);
  window.show();
  return application.exec();
}
