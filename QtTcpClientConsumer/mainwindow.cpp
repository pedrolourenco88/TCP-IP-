#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include "plotter.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    // Alocação de Memória
    socket = new QTcpSocket(this);
    timer = new QTimer(this);

    // Mapeamento de Eventos de Rede
    connect(socket, &QTcpSocket::connected, this, [](){
        qDebug() << "Consumidor: Conectado ao Servidor.";
    });
    connect(socket, &QTcpSocket::disconnected, this, [](){
        qDebug() << "Consumidor: Desconectado.";
    });
    connect(socket, &QTcpSocket::readyRead, this, &MainWindow::dataReceived);

    // Mapeamento da Automação (Relógio)
    connect(timer, &QTimer::timeout, this, &MainWindow::getData);

    // Mapeamento da Interface Gráfica (Botões e Sliders)
    connect(ui->btnConnect, &QPushButton::clicked, this, &MainWindow::tcpConnect);
    connect(ui->btnDisconnect, &QPushButton::clicked, this, &MainWindow::tcpDisconnect);
    connect(ui->btnUpdate, &QPushButton::clicked, this, &MainWindow::updateIPList);
    connect(ui->btnStart, &QPushButton::clicked, this, &MainWindow::startConsuming);
    connect(ui->btnStop, &QPushButton::clicked, this, &MainWindow::stopConsuming);
    connect(ui->sliderTiming, &QSlider::valueChanged, ui->labelTiming, qOverload<int>(&QLabel::setNum));
}

void MainWindow::tcpConnect() {
    QString ip = ui->lineEditIP->text();
    socket->connectToHost(ip, 1234);
}

void MainWindow::tcpDisconnect() {
    if(socket->state() == QAbstractSocket::ConnectedState) {
        socket->disconnectFromHost();
    }
}

void MainWindow::updateIPList() {
    if(socket->state() == QAbstractSocket::ConnectedState) {
        ui->listWidgetIPs->clear(); // Limpa a lista velha antes de atualizar
        socket->write("list\r\n");
    }
}

void MainWindow::startConsuming() {
    int intervalo = ui->sliderTiming->value() * 1000;
    if (intervalo > 0) {
        timer->start(intervalo);
    }
}

void MainWindow::stopConsuming() {
    timer->stop();
}

void MainWindow::getData() {
    if(socket->state() != QAbstractSocket::ConnectedState) return;

    if(ui->listWidgetIPs->currentItem() == nullptr) {
        qDebug() << "Aviso: Selecione um IP na lista para consumir os dados.";
        return;
    }

    QString ipSelecionado = ui->listWidgetIPs->currentItem()->text();
    QString comando = QString("get %1 5\r\n").arg(ipSelecionado);
    socket->write(comando.toUtf8());
}

void MainWindow::dataReceived() {
    while(socket->canReadLine()) {
        QString linha = socket->readLine().trimmed();
        QStringList partes = linha.split(" ", Qt::SkipEmptyParts);

        // Dado Numérico (Tempo e Valor)
        if(partes.size() == 2) {
            bool tempoOk, valorOk;
            qint64 timestamp = partes.at(0).toLongLong(&tempoOk);
            float valor = partes.at(1).toFloat(&valorOk);

            if(tempoOk && valorOk) {
                ui->widgetGraph->addData(timestamp, valor); // Injeta os dados limpos diretamente na nossa classe gráfica
            }
        }
        // Endereço IP (Resposta do Update)
        else if (partes.size() == 1) {
            QString ip = partes.at(0);
            QList<QListWidgetItem*> itensEncontrados = ui->listWidgetIPs->findItems(ip, Qt::MatchExactly);
            if(itensEncontrados.isEmpty()){
                ui->listWidgetIPs->addItem(ip);
            }
        }
    }
}

MainWindow::~MainWindow() {
    delete ui;
}