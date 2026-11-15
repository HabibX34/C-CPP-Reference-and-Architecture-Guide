//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.09] XDG GlobalShortcuts portal — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Accept the compositor prompt and activate the chosen shortcut. Unsupported or denied
/// registration exits separately.
/// Expected result: Accept the compositor prompt and activate the chosen shortcut. Unsupported or
/// denied registration exits separately.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/portal_hotkey/main.cpp
/// Platform: Linux desktop with GlobalShortcuts portal and Qt DBus
/// Build target: guide_4_05_09

#include <QCoreApplication>
#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusMetaType>
#include <QDBusObjectPath>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QTimer>
#include <QUuid>
#include <QVariantMap>

struct Shortcut {
    QString id;
    QVariantMap options;
};
Q_DECLARE_METATYPE(Shortcut)
using Shortcuts = QList<Shortcut>;
Q_DECLARE_METATYPE(Shortcuts)

QDBusArgument &operator<<(QDBusArgument &a, const Shortcut &s) {
    a.beginStructure();
    a << s.id << s.options;
    a.endStructure();
    return a;
}
const QDBusArgument &operator>>(const QDBusArgument &a, Shortcut &s) {
    a.beginStructure();
    a >> s.id >> s.options;
    a.endStructure();
    return a;
}

class Portal final : public QObject {
    Q_OBJECT
    const QString service = "org.freedesktop.portal.Desktop";
    QDBusConnection bus = QDBusConnection::sessionBus();
    QDBusInterface api{service, "/org/freedesktop/portal/desktop",
                       //# [4.05.09] XDG GlobalShortcuts portal: Negotiates shortcuts through a desktop portal with a
                       //# session handle and asynchronous Request.Response signals. The compositor decides availability
                       //# and authorization.
                       "org.freedesktop.portal.GlobalShortcuts", bus};
    QDBusObjectPath session;
    static QString token() {
        return "ref" + QUuid::createUuid().toString(QUuid::Id128);
    }
    template <class Start> void subscribe(const QString &t, const char *slot, Start start) {
        QString sender = bus.baseService().mid(1);
        sender.replace('.', '_');
        const QString path = "/org/freedesktop/portal/desktop/request/" + sender + "/" + t;
        /// Install the match before sending the request.
        if (!bus.connect(service, path, "org.freedesktop.portal.Request", "Response", this, slot)) {
            qApp->exit(2);
            return;
        }
        auto *watcher = new QDBusPendingCallWatcher(start(), this);
        connect(watcher, &QDBusPendingCallWatcher::finished, this, [watcher, path] {
            QDBusPendingReply<QDBusObjectPath> reply = *watcher;
            if (reply.isError() || reply.value().path() != path)
                qApp->exit(2);
            watcher->deleteLater();
        });
    }

  public:
    void start() {
        if (!api.isValid()) {
            qApp->exit(2);
            return;
        }
        const auto t = token();
        const QVariantMap options{{"handle_token", t}, {"session_handle_token", token()}};
        subscribe(t, SLOT(created(uint, QVariantMap)),
                  [&] { return api.asyncCall("CreateSession", options); });
    }
    ~Portal() override {
        if (!session.path().isEmpty()) {
            QDBusInterface owned(service, session.path(), "org.freedesktop.portal.Session", bus);
            owned.call(QDBus::NoBlock, "Close");
        }
    }
  private slots:
    void created(uint response, const QVariantMap &results) {
        if (response != 0) {
            qApp->exit(2);
            return;
        }
        const QVariant value = results.value("session_handle");
        const QString path = value.canConvert<QDBusObjectPath>()
                                 ? value.value<QDBusObjectPath>().path()
                                 : value.toString();
        if (!path.startsWith("/org/freedesktop/portal/desktop/session/")) {
            qApp->exit(2);
            return;
        }
        session = QDBusObjectPath(path);
        if (!bus.connect(service, "/org/freedesktop/portal/desktop",
                         "org.freedesktop.portal.GlobalShortcuts", "Activated", this,
                         SLOT(activated(QDBusObjectPath, QString, qulonglong, QVariantMap)))) {
            qApp->exit(2);
            return;
        }
        const Shortcuts shortcuts{{"ref", {{"description", "Reference action"}}}};
        const auto t = token();
        const QVariantMap options{{"handle_token", t}};
        subscribe(t, SLOT(bound(uint, QVariantMap)), [&] {
            return api.asyncCall("BindShortcuts", QVariant::fromValue(session),
                                 QVariant::fromValue(shortcuts), QString{}, options);
        });
    }
    void bound(uint response, const QVariantMap &) {
        if (response != 0)
            qApp->exit(2);
    }
    void activated(const QDBusObjectPath &path, const QString &id, qulonglong,
                   const QVariantMap &) {
        if (path == session && id == "ref")
            qApp->exit(0);
    }
};
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    qDBusRegisterMetaType<Shortcut>();
    qDBusRegisterMetaType<Shortcuts>();
    Portal portal;
    QTimer::singleShot(0, &portal, [&] { portal.start(); });
    QTimer::singleShot(60000, &app, [&] { app.exit(3); });
    return app.exec();
}
#include "main.moc"
