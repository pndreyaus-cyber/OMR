#include <string>
#include <memory>
#include <iostream>
#include "AppQml.h"
#include "Sender.h"
#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QWidget>

#include "ToDoModel.h"
#include "ToDoList.h"

using namespace std;

void AppQml::run(std::shared_ptr<Sender> sender){
    char* argv[] = { (char*)"Recogniser" };
    int argc = 1;
    QApplication app(argc, argv);

    qmlRegisterType<ToDoModel>("ToDo", 1, 0, "ToDoModel");
    qmlRegisterUncreatableType<ToDoList>("ToDo", 1, 0, "ToDoList",
        QStringLiteral("ToDoList should not be created in QML"));

    ToDoList toDoList(sender);

    QQmlApplicationEngine engine;

    engine.rootContext()->setContextProperty(QStringLiteral("toDoList"), &toDoList);
    const QUrl url(QStringLiteral("../qml/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);

    engine.load(url);

    app.exec();
}
