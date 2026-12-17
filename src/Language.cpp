#include "Language.h"

#include <QActionGroup>
#include <QApplication>
#include <QLibraryInfo>
#include <QLocale>
#include <QMenu>
#include <QMessageBox>
#include <QSettings>
#include <QTranslator>

namespace Language {
namespace {
struct LanguageOption {
    const char *code;
    const char *name;
};

constexpr LanguageOption options[] = {
    {"en", "English"}, {"es", "Español"}, {"ru", "Русский"}
};

QString selectedLanguage()
{
    const QString code = QSettings().value("language", QLocale::system().name().left(2)).toString();
    for (const auto &option : options) {
        if (code == option.code)
            return code;
    }
    return QStringLiteral("en");
}
} // namespace

void install()
{
    const QString code = selectedLanguage();
    QLocale::setDefault(QLocale(code));
    auto *qt = new QTranslator(qApp);
    if (qt->load("qtbase_" + code, QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
        qApp->installTranslator(qt);

    auto *paint = new QTranslator(qApp);
    if (paint->load(":/translations/paint_" + code + ".qm"))
        qApp->installTranslator(paint);
}

void addMenu(QMenu *settings)
{
    auto *menu = settings->addMenu(QObject::tr("Язык"));
    auto *group = new QActionGroup(menu);
    const QString selected = selectedLanguage();
    for (const auto &option : options) {
        auto *action = menu->addAction(QString::fromUtf8(option.name));
        group->addAction(action);
        action->setCheckable(true);
        action->setChecked(selected == option.code);
        QObject::connect(action, &QAction::triggered, menu, [settings, code = option.code] {
            if (selectedLanguage() == code)
                return;
            QSettings().setValue("language", QString::fromLatin1(code));
            QMessageBox::information(settings->window(), QObject::tr("Язык"),
                QObject::tr("Язык изменится при следующем запуске LinuxPaint."));
        });
    }
}
} // namespace Language
