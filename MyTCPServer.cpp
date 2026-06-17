#include "MyTCPServer.h"

MyTCPServer::MyTCPServer(int port, QObject *parent)
    : QObject{parent}
{
    _server = new QTcpServer(this);
    connect(_server, &QTcpServer::newConnection, this, &MyTCPServer::on_client_connecting);

    _isStarted = _server->listen(QHostAddress::Any, port);
    if(!_isStarted){
        qDebug() << "Server could not start";
    } else {
        qDebug() << "Server started...";
    }


}



void MyTCPServer::on_client_connecting()
{
    qDebug() << "A client connected to the server!";
    QTcpSocket* socket = _server->nextPendingConnection();

    connect(socket, &QTcpSocket::readyRead, this, &MyTCPServer::clientDataReady);
    connect(socket, &QTcpSocket::disconnected, this, &MyTCPServer::clientDataDisconnected);
    _socketsList.append(socket);

    qDebug() << "Socket state:" << socket->state();

    auto written = socket->write("Welcome to this server");
    socket->flush();

    qDebug() << "Bytes written:" << written;
    emit newClientConnected();
}




void MyTCPServer::clientDataReady()
{
    auto socket = qobject_cast<QTcpSocket *>(sender());
    auto data = QString(socket->readAll());
    emit dataReceived(data);
    foreach (auto s, _socketsList) {
        if(s != socket) {
            s->write(data.toUtf8());
        }

    }
}



void MyTCPServer::clientDataDisconnected()
{
    emit clientDisConnect();
}



bool MyTCPServer::isStarted() const
{
    return _isStarted;
}



void MyTCPServer::sendToAll(QString message)
{
    foreach (auto socket, _socketsList) {
        socket->write(message.toUtf8());
    }
}
