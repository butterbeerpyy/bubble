#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QApplication *app)
    : QWidget(nullptr)
    , ui(new Ui::Widget)
    , App(app)
{
    ui->setupUi(this);
    setWindowFlags(Qt::Drawer);
    setWindowTitle("Begin page");

    // 设置背景为渐变灰色
    QString styleSheet = "QWidget { "
                         "    background: qlineargradient(x1: 0, y1: 0, x2: 0, y2: 1, "
                         "                                stop: 0 #E0E0E0, stop: 1 #A0A0A0); "
                         "}";

    // 设置按钮为粉色
    styleSheet += "QPushButton { "
                  "    background-color: #ADD8E6; "
                  "    border: 2px solid #FF6347; "
                  "    border-radius: 5px; "
                  "    padding: 5px; "
                  "}";

    setStyleSheet(styleSheet);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::bubbleslot()
{
    shit tmp{this,1};
    (new Dialog(&tmp))->show();
}

void Widget::quickslot()
{
    shit tmp{this,2};
    (new Dialog(&tmp))->show();
}

void Widget::closeEvent(QCloseEvent *event)
{
    App->quit();
}
