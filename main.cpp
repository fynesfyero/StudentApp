#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "StudentModel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    StudentModel model;

    model.loadFromFile();

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("studentModel", &model);

    engine.loadFromModule("StudentApp", "Main");

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}