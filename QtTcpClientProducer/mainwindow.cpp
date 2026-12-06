#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent), ui(new Ui::MainWindow){
    ui->setupUi(this);

    // Alocação associada à árvore do Qt (Sem necessidade de delete manual)
    socket = new QTcpSocket(this);

    // Mapeamento: Reação automática aos estados do socket
    connect(socket, &QTcpSocket::connected, this, [](){
        qDebug() << "STATUS: Conectado com sucesso!";
    });
    connect(socket, &QTcpSocket::disconnected, this, [](){
        qDebug() << "STATUS: Desconectado.";
    });
    connect(socket, &QTcpSocket::errorOccurred, this, &MainWindow::erroDeConexao);
    connect(socket, &QTcpSocket::bytesWritten, this, [](qint64 bytes){
        qDebug() << "Escrita:" << bytes << "bytes escritos.";
    });

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::putData);

    // Conexão dos botões da interface aos métodos
    connect(ui->btnConnect, &QPushButton::clicked, this, &MainWindow::tcpConnect);
    // função lambda simples
    connect(ui->btnDisconnect, &QPushButton::clicked, this, [this](){
        if(socket->state() == QAbstractSocket::ConnectedState) socket->disconnectFromHost();
    });
    connect(ui->btnStart, &QPushButton::clicked, this, &MainWindow::iniciarTransmissao);
    connect(ui->btnStop, &QPushButton::clicked, this, &MainWindow::pararTransmissao);

    // Conexão visual: Atualizar os LCDs e Labels quando os sliders se moverem
    connect(ui->sliderMin, &QSlider::valueChanged, ui->lcdMin, qOverload<int>(&QLCDNumber::display));
    connect(ui->sliderMax, &QSlider::valueChanged, ui->lcdMax, qOverload<int>(&QLCDNumber::display));
    connect(ui->sliderTiming, &QSlider::valueChanged, ui->labelTiming, qOverload<int>(&QLabel::setNum));
}

void MainWindow::tcpConnect(){
    QString ip = ui->lineEditIP->text();
    socket->connectToHost(ip, 1234);
}

void MainWindow::putData(){
    if(socket->state() == QAbstractSocket::ConnectedState){
        qint64 msecdate = QDateTime::currentMSecsSinceEpoch();

        // Leitura dinâmica dos valores definidos pelo usuário na interface
        int min = ui->sliderMin->value();
        int max = ui->sliderMax->value();

        // Proteção matemática: garantir que max seja maior ou igual a min
        if (min > max) std::swap(min    , max);

        // Geração do valor aleatório dentro da faixa estipulada
        int valorGerado = min + (rand() % (max - min + 1));

        QString str = QString("set %1 %2\r\n").arg(msecdate).arg(valorGerado);
        socket->write(str.toUtf8());

        // Exibição dos dados na janela de texto conforme exigido
        ui->textBrowser->append(str.trimmed());
    } else {
        qDebug() << "Falha: O socket não está conectado.";
    }
}

void MainWindow::erroDeConexao(QAbstractSocket::SocketError error) {
    qDebug() << "ERRO DE REDE:" << error << "-" << socket->errorString();
}

void MainWindow::iniciarTransmissao() {
    // Lê o valor do slider de tempo (multiplicamos por 1000 para ficcar em segundos)
    int intervalo = ui->sliderTiming->value() * 1000;

    // Proteção: não iniciar se o intervalo for 0
    if (intervalo > 0) {
        timer->start(intervalo);
    }
}

void MainWindow::pararTransmissao() {
    timer->stop();
}

MainWindow::~MainWindow(){
    // O socket é destruído automaticamente pelo gerenciamento de parentesco do Qt.
    delete ui;
}