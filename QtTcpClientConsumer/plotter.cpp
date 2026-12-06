#include "plotter.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <algorithm>

Plotter::Plotter(QWidget *parent) : QWidget(parent) {}

void Plotter::addData(qint64 tempo, float valor) {
    // Insere o valor. Se o tempo já existir (dados repetidos do servidor), ele apenas atualiza.
    dados[tempo] = valor;

    // Limitador de Memória: Mantém apenas as últimas 30 amostras exclusivas
    while(dados.size() > 30) {
        dados.erase(dados.begin()); // Remove o nó com o tempo mais antigo
    }

    // Força a interface gráfica a redesenhar
    update();
}

void Plotter::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);

    // Ativação do filtro de suavização de bordas
    painter.setRenderHint(QPainter::Antialiasing);
    // Fundo
    painter.setBrush(QBrush(QColor(255, 255, 200, 255)));
    // Caneta do gráfico
    painter.setPen(Qt::NoPen);
    painter.drawRect(0, 0, width(), height());
    // Aborta se não houver dados suficientes para uma linha
    if(dados.size() < 2) return;

    painter.setPen(QPen(Qt::blue, 2));
    // O map já é ordenado. O primeiro iterador é o minT, o último é o maxT.
    qint64 minT = dados.begin()->first;
    qint64 maxT = dados.rbegin()->first;
    // Varredura linear para encontrar os limites de Valor (eixo Y)
    float minV = dados.begin()->second;
    float maxV = dados.begin()->second;
    for(auto const& par : dados) {
        if(par.second < minV) minV = par.second;
        if(par.second > maxV) maxV = par.second;
    }

    if(maxT == minT) maxT = minT + 1;
    if(maxV == minV) maxV = minV + 1;
    // Lógica de iteração utilizando ponteiros iteradores
    auto it = dados.begin();
    auto next_it = std::next(it);

    while(next_it != dados.end()) {
        int x1 = (it->first - minT) * width() / (maxT - minT);
        int y1 = height() - ((it->second - minV) * height() / (maxV - minV));

        int x2 = (next_it->first - minT) * width() / (maxT - minT);
        int y2 = height() - ((next_it->second - minV) * height() / (maxV - minV));

        painter.drawLine(x1, y1, x2, y2);

        it++;
        next_it++;
    }
}