#include <QObject>
#include <QThread>
#include <QtGui/QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "../include/aim65.h"
#include "../include/ui/uiproxycollection.h"
#include "../include/debug/aiminspector.h"
#include "../include/ui/aim65proxy.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    UiProxyCollection* proxyCollection = UiProxyCollection::GetInstance();
    Aim65Proxy* aim65Proxy = new Aim65Proxy(Aim65::GetInstance());

    QThread aimThread;
    aim65Proxy->moveToThread(&aimThread);
    QObject::connect(&aimThread, &QThread::started, aim65Proxy, &Aim65Proxy::Start);
    aimThread.start();

    // Context properties must be set before load() so that initial bindings
    // evaluate against real objects, not undefined (Q3).
    // A single engine loads both windows (Q4).
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("aimInspector", AimInspector::GetInstance());
    engine.rootContext()->setContextProperty("aim65",        proxyCollection->GetAim65Proxy());
    engine.rootContext()->setContextProperty("keyboard",     proxyCollection->GetKeyboardProxy());
    engine.rootContext()->setContextProperty("ledDisplay",   proxyCollection->GetLedDisplayProxy());
    engine.load(QUrl("qml/EMU65/main.qml"));
    engine.load(QUrl("qml/EMU65/aiminspector.qml"));

    return app.exec();
}
