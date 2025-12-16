#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QProgressBar>
#include <QVector>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void analyzePassword();
    void showSuggestions();
    void resetUI();

private:
    QWidget *central;

    QLineEdit *passwordInput;
    QPushButton *analyzeBtn;
    QPushButton *suggestBtn;
    QPushButton *resetBtn;

    QProgressBar *strengthBar;
    QLabel *strengthLabel;
    QLabel *crackTimeLabel;

    QVector<QLabel*> ruleLabels;
    QLabel *suggestionBox;

    void setupUI();
    int calculateStrength(const QString &pwd);
    void evaluateRules(const QString &pwd);
    QString estimateCrackTime(const QString &pwd);
};

#endif
