#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStyle>
#include "MyTCPServer.h"




QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_btnStartServer_clicked();

    void handleNewClient();

    void on_btnSendToAll_clicked();
    void clientDisconnected();
    void clientDataReceived(QString message);

private:
    Ui::MainWindow *ui;
    MyTCPServer *_server;
};
#endif // MAINWINDOW_H
