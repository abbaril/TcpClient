#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    _server = nullptr;
}

MainWindow::~MainWindow()
{
    delete ui;
}



void MainWindow::on_btnStartServer_clicked()
{
    if(_server == nullptr) {
        auto port = ui->spnServerPort->value();
        _server = new MyTCPServer(port);
        connect(_server, &MyTCPServer::newClientConnected, this, &MainWindow::handleNewClient);
        connect(_server, &MyTCPServer::dataReceived, this, &MainWindow::clientDataReceived);
        connect(_server, &MyTCPServer::clientDisConnect, this, &MainWindow::clientDisconnected);
    }

    QString state = _server->isStarted() ? "1" : "0";
    qDebug() << "Setting state to:" << state;

    ui->lblConnectionStatus->setProperty("state", state);
    ui->lblConnectionStatus->style()->polish(ui->lblConnectionStatus);
    ui->lblConnectionStatus->update();


}



void MainWindow::handleNewClient()
{
    ui->lstConsole->addItem("New Client Connected...");

}





void MainWindow::on_btnSendToAll_clicked()
{
    auto message  = ui->lnMessage->text().trimmed();
    _server->sendToAll(message);
}



void MainWindow::clientDisconnected()
{
    ui->lstConsole->addItem("Client Disconnected");
}



void MainWindow::clientDataReceived(QString message)
{
    ui->lstConsole->addItem(message);
}






