#include "Dialogs.h"
#include "Language.h"
#include "MainWindow.h"
#include <QApplication>
#include <QMenu>
#include <QMessageBox>
#include <QSettings>
#include <QTemporaryDir>
#include <QTimer>
#include <QToolButton>

int main(int argc, char **argv)
{
    QTemporaryDir config;
    if (!config.isValid())
        return 1;
    qputenv("XDG_CONFIG_HOME", config.path().toUtf8());
    QApplication app(argc, argv);
    app.setOrganizationName("linux-paint");
    app.setApplicationName("linux-paint");
    const bool spanish = app.arguments().value(1) == "es";
    QSettings().setValue("language", spanish ? "es" : "en");
    Language::install();
    MainWindow window;
    SettingsDialog dialog(AppSettings{});
    const QString settings = spanish ? "Configuración" : "Settings";
    if (dialog.windowTitle() != settings ||
        !window.windowTitle().contains(spanish ? "Sin título" : "Untitled"))
        return 2;

    QMenu *languages = nullptr;
    for (auto *button : window.findChildren<QToolButton *>()) {
        if (button->toolTip() != settings || !button->menu())
            continue;
        for (auto *item : button->menu()->actions()) {
            if (item->text() == (spanish ? "Idioma" : "Language"))
                languages = item->menu();
        }
    }
    if (!languages)
        return 3;

    for (auto *action : languages->actions()) {
        if (action->text() != (spanish ? "English" : "Español"))
            continue;
        if (action->isChecked())
            return 4;
        QTimer::singleShot(0, [] {
            if (auto *box = qobject_cast<QMessageBox *>(QApplication::activeModalWidget()))
                box->accept();
        });
        action->trigger();
        const QString saved = QSettings().value("language").toString();
        return action->isChecked() && saved == (spanish ? "en" : "es") ? 0 : 5;
    }
    return 6;
}
