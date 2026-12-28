#include <QApplication>
#include <QCheckBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QProcess>
#include <QPushButton>
#include <QStandardItemModel>
#include <QTableWidget>
#include <QWidget>
#include "Options.hpp"
#include <fstream>
#include <ctime>



int xPos = (10 * 10) * 10 / 2;
int yPos = (10 * 10) * 10 / 2;

int main(int argc, char *argv[])
{

    QProcess process;
    QApplication app(argc, argv);

    struct tm times;

    if (times.tm_hour < 11 && times.tm_hour > 11) {

        QPalette pal = app.palette();
        pal.setColor(QPalette::Window, QColor(255, 255, 255));
        app.setPalette(pal);
    }

    else if (times.tm_hour > 12 && times.tm_hour < 16){

        QPalette pal = app.palette();
        pal.setColor(QPalette::Window, QColor(20, 20, 20));
        app.setPalette(pal);
    }

    IPositions pos;
    pos.x = xPos;
    pos.y = yPos;

    QLabel *l = new QLabel("Zrafty Multi Tool - By Ryan J");
    QLabel *label = new QLabel("Current Version: v1.0");

    QPushButton *button = new QPushButton("New Window");

    QWidget *win = new QWidget;
    win->setFixedSize(400, 700);

    QVBoxLayout *layout_1 = new QVBoxLayout(win);
    l->setAlignment(Qt::AlignCenter);
    layout_1->addWidget(l);


    QFont *f = new QFont("sans-serif", 11, QFont::Bold);
    QFont *font = new QFont("sans-serif", 12, QFont::Bold, QFont::Capitalize);

    f->setCapitalization(QFont::AllUppercase);
    label->setFont(*f);
    font->setCapitalization(QFont::AllUppercase);
    l->setFont(*font);
    label->setAlignment(Qt::AlignCenter);
    layout_1->addWidget(label);

    QWidget *wid = new QWidget;
    QHBoxLayout *layout_2 = new QHBoxLayout(wid);

    QWidget *toolWindow = new QWidget;

    QPushButton::connect(button, &QPushButton::clicked, [&]() {
        UIChangeds::UsersChanged();


        win->setVisible(false);
        wid->setVisible(true);

        wid->setFixedSize(pos.x, pos.y);
        toolWindow->setFixedSize(pos.x, pos.y);


        for(auto i = 0; i < 1; i++) {

            QPushButton *buttons = new QPushButton("Close [x]");
            QPushButton *button2 = new QPushButton("Show");

            QPushButton::connect(button2, &QPushButton::clicked, [&]() {

                wid->setVisible(false);
                win->setVisible(false);

                toolWindow->setVisible(true);
            });

            button2->show();
            buttons->show();
            layout_2->addWidget(buttons);
            layout_2->addWidget(button2);
            button->setFixedSize(100, 100);
        }
    });


    QPushButton *btn = new QPushButton("Generate Color | Send to File");
    layout_1->addWidget(btn);

    srand(time(0));

    QPushButton::connect(btn, &QPushButton::clicked, [&]() {

        int randR = rand() % 254 + 1;
        int randG = rand() % 254 + 1;
        int randB = rand() % 254 + 1;

        std::ofstream files("main.color.gen.txt");
        if (files.is_open()) {

            files << "R: " << randR << "\n";
            files << "G: " << randG << "\n";
            files << "B: " << randB << "\n";

            files.close();
        }

    });

    win->show();
    button->show();

    layout_1->addWidget(button);

    app.exec();

    return EXIT_SUCCESS;
}