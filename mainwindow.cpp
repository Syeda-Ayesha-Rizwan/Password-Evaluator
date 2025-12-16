#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QFont>
#include <QRegularExpression>
#include <QSet>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI()
{
    setWindowTitle("🔐 Professional Password Evaluator");
    setMinimumSize(1200, 700);

    central = new QWidget(this);
    setCentralWidget(central);

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->setContentsMargins(25,25,25,25);
    mainLayout->setSpacing(25);

    QVBoxLayout *leftLayout = new QVBoxLayout;
    QVBoxLayout *rightLayout = new QVBoxLayout;
    leftLayout->setSpacing(20);
    rightLayout->setSpacing(20);

    // TITLE
    QLabel *title = new QLabel("Secure Password Evaluator");
    title->setFont(QFont("Arial", 24, QFont::Bold));
    title->setAlignment(Qt::AlignCenter);
    leftLayout->addWidget(title);

    // INSTRUCTIONS
    QLabel *instruction = new QLabel(
        "Enter a password below to evaluate its strength.\n"
        "Password length must be between 8 and 12 characters.\n"
        "You will see cryptography-based rule checks, strength score, and estimated cracking time."
        );
    instruction->setAlignment(Qt::AlignCenter);
    instruction->setWordWrap(true);
    leftLayout->addWidget(instruction);

    // PASSWORD INPUT
    QGroupBox *passwordBox = new QGroupBox("Password Input");
    QGridLayout *passLayout = new QGridLayout;
    passwordInput = new QLineEdit;
    passwordInput->setPlaceholderText("Enter password");
    passwordInput->setEchoMode(QLineEdit::Password);

    analyzeBtn = new QPushButton("Analyze");
    resetBtn = new QPushButton("Reset"); // RESET BUTTON

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addWidget(analyzeBtn);
    btnLayout->addWidget(resetBtn);

    passLayout->addWidget(passwordInput,0,0,1,2);
    passLayout->addLayout(btnLayout,1,0,1,2);

    passwordBox->setLayout(passLayout);
    leftLayout->addWidget(passwordBox);

    // STRENGTH
    QGroupBox *strengthBox = new QGroupBox("Strength Evaluation");
    QVBoxLayout *strengthLayout = new QVBoxLayout;
    strengthLabel = new QLabel("Strength: Not evaluated");
    strengthBar = new QProgressBar;
    strengthBar->setRange(0,100);
    crackTimeLabel = new QLabel("Estimated crack time: N/A");
    strengthLayout->addWidget(strengthLabel);
    strengthLayout->addWidget(strengthBar);
    strengthLayout->addWidget(crackTimeLabel);
    strengthBox->setLayout(strengthLayout);
    leftLayout->addWidget(strengthBox);

    // SUGGESTIONS
    QGroupBox *suggestBox = new QGroupBox("Suggestions");
    QVBoxLayout *suggestLayout = new QVBoxLayout;
    suggestBtn = new QPushButton("Show Suggestions");
    suggestBtn->setEnabled(false);
    suggestionBox = new QLabel;
    suggestionBox->setWordWrap(true);
    suggestionBox->setStyleSheet("color:#b00020;");
    suggestLayout->addWidget(suggestBtn);
    suggestLayout->addWidget(suggestionBox);
    suggestBox->setLayout(suggestLayout);
    leftLayout->addWidget(suggestBox);
    leftLayout->addStretch(2);

    // RULES
    QGroupBox *rulesBox = new QGroupBox("Cryptography Rules");
    QVBoxLayout *rulesLayout = new QVBoxLayout;
    QStringList ruleTexts = {
        "Length 8-12 characters",
        "Contains uppercase letters",
        "Contains lowercase letters",
        "Contains digits",
        "Contains special characters",
        "No sequential patterns (abc / 123)",
        "No repeated characters",
        "High uniqueness",
        "Not a common password",
        "No dictionary words"
    };
    for(const QString &text : ruleTexts)
    {
        QLabel *label = new QLabel(text + " ❌");
        label->setStyleSheet("color:#d32f2f;"); // red initially
        ruleLabels.push_back(label);
        rulesLayout->addWidget(label);
    }
    rulesBox->setLayout(rulesLayout);
    rightLayout->addWidget(rulesBox);
    rightLayout->addStretch(2);

    mainLayout->addLayout(leftLayout,2);
    mainLayout->addLayout(rightLayout,1);
    central->setLayout(mainLayout);

    // Connections
    connect(analyzeBtn,&QPushButton::clicked,this,&MainWindow::analyzePassword);
    connect(suggestBtn,&QPushButton::clicked,this,&MainWindow::showSuggestions);
    connect(resetBtn,&QPushButton::clicked,this,&MainWindow::resetUI);
}

// ===== RESET =====
void MainWindow::resetUI()
{
    passwordInput->clear();

    for(QLabel* l : ruleLabels)
    {
        l->setText(l->text().split(" ").first() + " ❌");
        l->setStyleSheet("color:#d32f2f;");
    }

    strengthBar->setValue(0);
    strengthLabel->setText("Strength: Not evaluated");
    crackTimeLabel->setText("Estimated crack time: N/A");
    suggestionBox->setText("");
    suggestBtn->setEnabled(false);
}

// ===== ANALYSIS =====
void MainWindow::analyzePassword()
{
    QString pwd = passwordInput->text();
    if(pwd.isEmpty()) return;

    // Check length limits
    if(pwd.length() < 8 || pwd.length() > 12) {
        suggestionBox->setText("⚠ Password must be between 8 and 12 characters.");
        strengthBar->setValue(0);
        strengthLabel->setText("Strength: Invalid length");
        crackTimeLabel->setText("Estimated crack time: N/A");
        suggestBtn->setEnabled(false);
        return;
    }

    resetUI(); // Reset UI for new analysis

    evaluateRules(pwd);
    int score = calculateStrength(pwd);
    strengthBar->setValue(score);

    if(score < 40)
        strengthLabel->setText("Strength: Weak");
    else if(score < 70)
        strengthLabel->setText("Strength: Medium");
    else
        strengthLabel->setText("Strength: Strong");

    crackTimeLabel->setText("Estimated crack time: " + estimateCrackTime(pwd));
    suggestBtn->setEnabled(true);
}

// ===== RULE EVALUATION =====
void MainWindow::evaluateRules(const QString &pwd)
{
    // 1. Length
    if(pwd.length() >= 8 && pwd.length() <= 12){ ruleLabels[0]->setText("Length 8-12 characters ✅"); ruleLabels[0]->setStyleSheet("color:#388e3c;"); }

    // 2. Uppercase
    if(pwd.contains(QRegularExpression("[A-Z]"))){ ruleLabels[1]->setText("Contains uppercase letters ✅"); ruleLabels[1]->setStyleSheet("color:#388e3c;"); }

    // 3. Lowercase
    if(pwd.contains(QRegularExpression("[a-z]"))){ ruleLabels[2]->setText("Contains lowercase letters ✅"); ruleLabels[2]->setStyleSheet("color:#388e3c;"); }

    // 4. Digits
    if(pwd.contains(QRegularExpression("[0-9]"))){ ruleLabels[3]->setText("Contains digits ✅"); ruleLabels[3]->setStyleSheet("color:#388e3c;"); }

    // 5. Special
    if(pwd.contains(QRegularExpression("[^A-Za-z0-9]"))){ ruleLabels[4]->setText("Contains special characters ✅"); ruleLabels[4]->setStyleSheet("color:#388e3c;"); }

    // 6. No sequential
    if(!pwd.contains("123") && !pwd.contains("abc",Qt::CaseInsensitive)){ ruleLabels[5]->setText("No sequential patterns ✅"); ruleLabels[5]->setStyleSheet("color:#388e3c;"); }

    // 7. No repeats
    if(!pwd.contains(QRegularExpression("(.)\\1"))){ ruleLabels[6]->setText("No repeated characters ✅"); ruleLabels[6]->setStyleSheet("color:#388e3c;"); }

    // 8. High uniqueness
    QSet<QChar> uniqueChars;
    for(QChar c: pwd) uniqueChars.insert(c);
    if(uniqueChars.size()>pwd.length()/2){ ruleLabels[7]->setText("High uniqueness ✅"); ruleLabels[7]->setStyleSheet("color:#388e3c;"); }

    // 9. Not common
    if(pwd.toLower()!="password"){ ruleLabels[8]->setText("Not a common password ✅"); ruleLabels[8]->setStyleSheet("color:#388e3c;"); }

    // 10. No dictionary
    if(!pwd.contains("admin",Qt::CaseInsensitive)){ ruleLabels[9]->setText("No dictionary words ✅"); ruleLabels[9]->setStyleSheet("color:#388e3c;"); }
}

// ===== STRENGTH SCORE =====
int MainWindow::calculateStrength(const QString &pwd)
{
    int score=0;
    if(pwd.length()>=8 && pwd.length()<=12) score+=15;
    if(pwd.contains(QRegularExpression("[A-Z]"))) score+=10;
    if(pwd.contains(QRegularExpression("[a-z]"))) score+=10;
    if(pwd.contains(QRegularExpression("[0-9]"))) score+=10;
    if(pwd.contains(QRegularExpression("[^A-Za-z0-9]"))) score+=15;
    if(!pwd.contains("123") && !pwd.contains("abc",Qt::CaseInsensitive)) score+=10;
    if(!pwd.contains(QRegularExpression("(.)\\1"))) score+=10;
    QSet<QChar> uniqueChars;
    for(QChar c: pwd) uniqueChars.insert(c);
    if(uniqueChars.size()>pwd.length()/2) score+=10;
    if(pwd.toLower()!="password") score+=5;
    if(!pwd.contains("admin",Qt::CaseInsensitive)) score+=5;
    return qMin(score,100);
}

// ===== ESTIMATED CRACK TIME =====
QString MainWindow::estimateCrackTime(const QString &pwd)
{
    int charset=0;
    if(pwd.contains(QRegularExpression("[a-z]"))) charset+=26;
    if(pwd.contains(QRegularExpression("[A-Z]"))) charset+=26;
    if(pwd.contains(QRegularExpression("[0-9]"))) charset+=10;
    if(pwd.contains(QRegularExpression("[^A-Za-z0-9]"))) charset+=32;

    if(charset==0) charset=1;

    double logTime = pwd.length()*log10(charset) - 9;

    QString t;
    if(logTime<1) t="Instantly";
    else if(logTime<4) t="Seconds";
    else if(logTime<7) t="Minutes to Hours";
    else if(logTime<10) t="Days";
    else if(logTime<13) t="Years";
    else if(logTime<20) t="Thousands of years";
    else t="Millions of years";

    return t;
}

// ===== SUGGESTIONS =====
void MainWindow::showSuggestions()
{
    QString suggestions;
    for(int i=0;i<ruleLabels.size();i++)
    {
        if(ruleLabels[i]->text().endsWith("❌"))
            suggestions += "• " + ruleLabels[i]->text().split(" ❌").first() + "\n";
    }
    if(suggestions.isEmpty())
        suggestions = "✔ Excellent! Your password satisfies all rules.";

    suggestionBox->setText(suggestions);
}
