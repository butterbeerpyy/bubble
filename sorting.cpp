#include "sorting.h"
#include "ui_sorting.h"

#include <QPainter>
#include <QDebug>
#include <QLinearGradient>
//#include <QSound>

Sorting::Sorting(node *tmp) :
    QWidget(tmp->parent),
    ui(new Ui::Sorting)
{
    ui->setupUi(this);
    setWindowFlags(Qt::Drawer);
    setWindowModality(Qt::ApplicationModal);

    val = tmp->val;
    elements = *tmp->elements;
    swaping = *tmp->swaping;
    cnt = 0;

    startTimer(50);

}

Sorting::~Sorting()
{
    delete ui;
}

void Sorting::timerEvent(QTimerEvent *event)
{
    if(cnt >= swaping.size()) return;

    // 执行交换
    std::swap(elements[swaping[cnt].first], elements[swaping[cnt].second]);
    ++cnt;


    update();
}

void Sorting::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QLinearGradient gradient(0, 0, width(), height());
    gradient.setColorAt(0.0, QColor(240, 240, 240)); // 浅灰色
    gradient.setColorAt(1.0, QColor(180, 180, 180)); // 深灰色

    painter.setBrush(gradient);
    painter.drawRect(rect());

    painter.scale(1.0 * width() / val, 1.0 * height() / val);
    painter.translate(-0.5, 0.5);

    painter.setPen(QColorConstants::Svg::salmon);
    // 绘制条形图
    for(int i = 0; i < val; ++i)
    {
        painter.drawLine(i + 1, val, i + 1, val - elements[i]);
    }
}
