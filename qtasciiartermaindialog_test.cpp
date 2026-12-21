#include "qtasciiartermaindialog_test.h"

#include <memory>
#include <QPixmap>

#include "fileio.h"
#include "qtasciiartermaindialog.h"

#include <QApplication>
#include <QFileDialog>
#include <QFileInfo>
#include <QLineEdit>
#include <QKeyEvent>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTimer>

void ribi::qtasciiartermaindialog_test::all_tests()
{
  const ribi::fileio::FileIo f;
  const std::string tmp_filename { get_temp_filename(".png") };
  QVERIFY(!f.IsRegularFile(tmp_filename));
  //Load image from resources, save to file
  {
    QPixmap p(":/AsciiArter/images/R.png");
    QVERIFY(p.width() > 0);
    QVERIFY(p.height() > 0);
    const bool ok{p.save(tmp_filename.c_str())};
    QVERIFY(ok);
  }
  QVERIFY(f.IsRegularFile(tmp_filename));
  AsciiArterMainDialog dialog(tmp_filename,40);
  const std::vector<std::string> v {
    dialog.GetAsciiArt()
  };
  QVERIFY(!v.empty());

  //The desktop dialog
  {
    QtAsciiArterMainDialog d;
    d.show();
    //Without a file, changing the width shows nothing
    d.findChild<QSpinBox*>("box_width")->setValue(30);
    //Cancel the file dialog
    QTimer::singleShot(200, []() { if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); } } );
    d.findChild<QPushButton*>("button_load")->click();
    QVERIFY(d.GetFilename().empty());
    //Select a file in the file dialog
    QTimer::singleShot(200, [tmp_filename]()
      {
        QFileDialog * const file_dialog = qobject_cast<QFileDialog*>(QApplication::activeModalWidget());
        if (!file_dialog) return;
        //Type the filename, as a file dialog may not have read its folder yet
        file_dialog->findChild<QLineEdit*>("fileNameEdit")->setText(QFileInfo(tmp_filename.c_str()).absoluteFilePath());
        static_cast<QDialog*>(file_dialog)->accept();
      }
    );
    d.findChild<QPushButton*>("button_load")->click();
    QVERIFY(QFileInfo(d.GetFilename().c_str()) == QFileInfo(tmp_filename.c_str()));
    QVERIFY(!d.findChild<QPlainTextEdit*>()->toPlainText().isEmpty());
    d.findChild<QSpinBox*>("box_width")->setValue(20);
    QVERIFY(d.GetWidth() == 20);
    QKeyEvent other_key(QEvent::KeyPress, Qt::Key_A, Qt::NoModifier);
    QApplication::sendEvent(&d, &other_key);
    QVERIFY(d.isVisible());
    QKeyEvent escape(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
    QApplication::sendEvent(&d, &escape);
    QVERIFY(!d.isVisible());
  }
  f.DeleteFile(tmp_filename);
  QVERIFY(!f.IsRegularFile(tmp_filename));
}
