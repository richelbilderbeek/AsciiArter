#include "qtasciiartermenudialog_test.h"

#include <cassert>
#include <memory>

#include "fileio.h"
#include "qtasciiartermenudialog.h"

#include <QApplication>
#include <QKeyEvent>
#include <QPushButton>
#include <QTimer>

void ribi::qtasciiartermenudialog_test::all_tests()
{
  QtAsciiArterMenuDialog d;
  d.show();
  //Close every dialog that is shown
  QTimer timer;
  QObject::connect(&timer, &QTimer::timeout, []()
    {
      if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); }
    }
  );
  timer.start(100);
  d.findChild<QPushButton*>("button_about")->click();
  d.findChild<QPushButton*>("button_start")->click();
  QKeyEvent other_key(QEvent::KeyPress, Qt::Key_A, Qt::NoModifier);
  QApplication::sendEvent(&d, &other_key);
  QVERIFY(d.isVisible());
  QKeyEvent escape(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
  QApplication::sendEvent(&d, &escape);
  QVERIFY(!d.isVisible());
  d.show();
  d.findChild<QPushButton*>("button_quit")->click();
  QVERIFY(!d.isVisible());
}



