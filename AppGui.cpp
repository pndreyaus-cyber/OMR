#include <string>
#include <memory>
#include <iostream>
#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include "AppGui.h"
#include "Sender.h"

using namespace std;
const int MIN_VAL = 10;
//vector < vector<int> > Check(Table t1, Table t2);
void AppGui::run(std::shared_ptr<Sender> sender){
    cout << "Run gui app\n";
    char* args[] = { (char*)"AppName" };
    int argc = 1;
    QApplication app(argc, args);
    QWidget window;
    window.setWindowTitle("Проверка тестов");
    window.setGeometry(100, 100, 300, 200);

    QPushButton button("Загрузить изображение", &window);
    button.setGeometry(100, 80, 100, 30);

    QObject::connect(&button, &QPushButton::clicked, &app, &QApplication::quit);
    window.show();

    app.exec();
}
