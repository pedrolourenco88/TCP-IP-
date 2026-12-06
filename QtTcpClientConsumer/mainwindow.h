#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpSocket>
#include <QDebug>
#include <QTimer>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = 0);
  ~MainWindow();

public slots:
    void tcpConnect();
    void tcpDisconnect();
    void updateIPList();      // Solicita a lista de IPs (comando 'list')
    void startConsuming();    // Inicia o loop do QTimer
    void stopConsuming();     // Para o loop do QTimer
    void getData();           // Pede os dados de um IP específico (comando 'get')
    void dataReceived();      // Lida de forma assíncrona com os bytes que chegam
private:
  Ui::MainWindow *ui;
  QTcpSocket *socket;
  QTimer *timer;
};

#endif // MAINWINDOW_H
