#include "asciiartermaindialog.h"
#include "asciiartermenudialog.h"

#include <boost/test/unit_test.hpp>

#include <QFile>

#include "fileio.h"

BOOST_AUTO_TEST_CASE(ribi_ascii_arter_menu_dialog)
{
  const ribi::fileio::FileIo f;
  const std::string temp_filename = f.GetTempFileName();
  assert(!f.IsRegularFile(temp_filename));
  {
    QFile qfile(":/AsciiArter/images/R.png");
    qfile.copy(temp_filename.c_str());
  }
  BOOST_CHECK(f.IsRegularFile(temp_filename)
    && "Resource file must exist");

  const ribi::AsciiArterMainDialog d(temp_filename,20);
  BOOST_CHECK(!d.GetAsciiArt().empty());

  f.DeleteFile(temp_filename);
  assert(!f.IsRegularFile(temp_filename));
}

BOOST_AUTO_TEST_CASE(ribi_ascii_arter_menu_dialog_execute)
{
  const ribi::fileio::FileIo f;
  const std::string from = f.GetTempFileName(".png");
  const std::string to = f.GetTempFileName(".txt");
  {
    QFile qfile(":/AsciiArter/images/R.png");
    qfile.copy(from.c_str());
  }
  ribi::AsciiArterMenuDialog d;
  for (const std::string arg: {"--about", "--help", "--history", "--licence", "--version"})
  {
    BOOST_CHECK_EQUAL(d.Execute( {"AsciiArter", arg} ), 0);
  }
  BOOST_CHECK_EQUAL(d.Execute( {"AsciiArter"} ), 1);
  BOOST_CHECK_EQUAL(d.Execute( {"AsciiArter", from} ), 1);
  BOOST_CHECK_EQUAL(d.Execute( {"AsciiArter", from, to, "40", "x"} ), 1);
  BOOST_CHECK_EQUAL(d.Execute( {"AsciiArter", "absent.png", to} ), 1);
  BOOST_CHECK_EQUAL(d.Execute( {"AsciiArter", from, to, "4"} ), 1);
  BOOST_CHECK_EQUAL(d.Execute( {"AsciiArter", from, to, "forty"} ), 1);
  BOOST_CHECK_EQUAL(d.Execute( {"AsciiArter", from, to} ), 0);
  BOOST_CHECK(f.IsRegularFile(to));
  BOOST_CHECK_EQUAL(d.Execute( {"AsciiArter", from, to, "40"} ), 0);
  f.DeleteFile(from);
  f.DeleteFile(to);
}
