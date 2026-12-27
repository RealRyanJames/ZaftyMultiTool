#include <QApplication>
#include <QCheckBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include "Options.hpp"
#include <fstream>

int main(int argc, char *argv[])
{

    QApplication app(argc, argv);
    QLabel *l = new QLabel("Zrafty Multi Tool - By Ryan J");
    QLabel *label = new QLabel("Current Version: v1.0");

    QPushButton *button = new QPushButton("New Window");

    QWidget *win = new QWidget;
    win->setFixedSize(400, 700);

    QVBoxLayout *layout_1 = new QVBoxLayout(win);
    l->setAlignment(Qt::AlignCenter);
    layout_1->addWidget(l);
    label->setStyleSheet("border: 0.5px solid #101010; border-radius: 20px");

    QCheckBox *check = new QCheckBox("Y | N");
    win->setLayout(layout_1);

    QFont *f = new QFont("sans-serif", 11, QFont::Bold);
    QFont *font = new QFont("sans-serif", 12, QFont::Bold, QFont::Capitalize);

    f->setCapitalization(QFont::AllUppercase);
    label->setFont(*f);
    font->setCapitalization(QFont::AllUppercase);
    l->setFont(*font);
    label->setAlignment(Qt::AlignCenter);
    layout_1->addWidget(label);

    QPalette pal = label->palette();
    pal.setColor(QPalette::WindowText, QColor(20, 20, 20));
    label->setPalette(pal);

    QPushButton::connect(button, &QPushButton::clicked, [&]() {

        QWidget *wid = new QWidget;
        layout_1->addWidget(check);
        win->setVisible(!UIChangeds::UsersChanged::isShowing());
        UIChangeds::UsersChanged();
        wid->setVisible(UIChangeds::UsersChanged::isShowing());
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