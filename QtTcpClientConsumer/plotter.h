#ifndef PLOTTER_H
#define PLOTTER_H

#include <QWidget>
#include <map>

class Plotter : public QWidget
{
    Q_OBJECT
public:
    explicit Plotter(QWidget *parent = nullptr);
    void addData(qint64 tempo, float valor);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    // O map garante que os dados estarão sempre cronologicamente perfeitos e sem duplicatas
    std::map<qint64, float> dados;
};

#endif // PLOTTER_H