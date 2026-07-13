#include <QApplication>   // 应用程序类
#include <QWidget>        // 窗口组件类
#include <QVBoxLayout>    // 垂直布局
#include <QHBoxLayout>    // 水平布局
#include <QFormLayout>    // 表单布局
#include <QLabel>         // 标签
#include <QLineEdit>      // 单行输入框
#include <QObject>        // connect 所属基类
#include <QPushButton>    // 按钮
#include <QSqlDatabase>   // 数据库连接
#include <QSqlError>      // 数据库错误
#include <QSqlQuery>      // 数据库查询
#include <QDebug>         // 调试输出
#include <QMessageBox>    // 弹窗提示

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);// 创建应用程序对象

    //TODO 连接数据库 odbc连接
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("lululu");   // 设置ODBC数据源名称 DSN
    db.setUserName("root");       // 设置用户名
    db.setPassword("lhy20070221");       // 设置密码

    if (!db.open()) {
        qDebug() << "数据库连接失败:" << db.lastError().text();
    } else {
        qDebug() << "数据库连接成功!";
        // 设置字符集，防止中文乱码
        QSqlQuery charsetQuery(db);
        charsetQuery.exec("SET NAMES utf8mb4");
    }

    //TODO 页面创建 用户名 密码 登录按钮 注册按钮 流式布局
    QWidget window;
    window.setWindowTitle("登录系统");
    window.resize(400, 300);

    QVBoxLayout *mainLayout = new QVBoxLayout(&window);

    // 标题
    QLabel *titleLabel = new QLabel("用户登录");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; margin: 10px;");
    mainLayout->addWidget(titleLabel);

    // 表单布局 - 用户名和密码
    QFormLayout *formLayout = new QFormLayout();
    formLayout->setSpacing(15);
    formLayout->setContentsMargins(40, 20, 40, 10);

    QLineEdit *usernameEdit = new QLineEdit();
    usernameEdit->setPlaceholderText("请输入用户名");
    usernameEdit->setMinimumHeight(30);
    formLayout->addRow("用户名:", usernameEdit);

    QLineEdit *passwordEdit = new QLineEdit();
    passwordEdit->setPlaceholderText("请输入密码");
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setMinimumHeight(30);
    formLayout->addRow("密  码:", passwordEdit);

    mainLayout->addLayout(formLayout);

    // 按钮布局 - 登录和注册
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(20);
    buttonLayout->setContentsMargins(40, 10, 40, 20);

    QPushButton *loginBtn = new QPushButton("登录");
    loginBtn->setMinimumHeight(35);
    loginBtn->setCursor(Qt::PointingHandCursor);

    QPushButton *registerBtn = new QPushButton("注册");
    registerBtn->setMinimumHeight(35);
    registerBtn->setCursor(Qt::PointingHandCursor);

    buttonLayout->addWidget(loginBtn);
    buttonLayout->addWidget(registerBtn);
    mainLayout->addLayout(buttonLayout);

    //TODO 登录按钮点击事件处理
    QObject::connect(loginBtn, &QPushButton::clicked, [=]() {
        QString username = usernameEdit->text();
        QString password = passwordEdit->text();
        if (username.isEmpty() || password.isEmpty()) {
            QMessageBox::warning(nullptr, "提示", "请输入用户名和密码");
            return;
        }
        // 登录验证
        QSqlQuery query;
        query.prepare("SELECT * FROM t_user WHERE username = ? AND password = ?");
        query.addBindValue(username);
        query.addBindValue(password);
        if (query.exec() && query.next()) {
            // 登录成功，创建用户信息显示窗口
            QWidget *infoWindow = new QWidget();
            infoWindow->setWindowTitle("用户信息");
            infoWindow->resize(350, 350);
            infoWindow->setAttribute(Qt::WA_DeleteOnClose);

            QVBoxLayout *infoLayout = new QVBoxLayout(infoWindow);
            infoLayout->setSpacing(15);
            infoLayout->setContentsMargins(30, 30, 30, 30);

            QLabel *welcomeLabel = new QLabel("登录成功！");
            welcomeLabel->setAlignment(Qt::AlignCenter);
            welcomeLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: green;");
            infoLayout->addWidget(welcomeLabel);

            QFormLayout *infoFormLayout = new QFormLayout();
            infoFormLayout->setSpacing(10);

            QLabel *userLabel = new QLabel(username);
            userLabel->setStyleSheet("font-size: 14px;");
            infoFormLayout->addRow("用户名:", userLabel);

            QLabel *idLabel = new QLabel(QString::number(query.value("id").toInt()));
            idLabel->setStyleSheet("font-size: 14px;");
            infoFormLayout->addRow("用户ID:", idLabel);

            infoLayout->addLayout(infoFormLayout);

            // 按钮布局：退出登录、注销用户、修改信息、关闭
            QHBoxLayout *actionLayout = new QHBoxLayout();
            actionLayout->setSpacing(10);

            // 退出登录按钮
            QPushButton *logoutBtn = new QPushButton("退出登录");
            logoutBtn->setMinimumHeight(35);
            logoutBtn->setCursor(Qt::PointingHandCursor);
            logoutBtn->setStyleSheet("background-color: #FFA500; color: white;");
            QObject::connect(logoutBtn, &QPushButton::clicked, [=]() {
                usernameEdit->clear();
                passwordEdit->clear();
                infoWindow->close();
                QMessageBox::information(nullptr, "退出登录", "您已成功退出登录！");
            });

            // 注销用户按钮
            QPushButton *deleteBtn = new QPushButton("注销用户");
            deleteBtn->setMinimumHeight(35);
            deleteBtn->setCursor(Qt::PointingHandCursor);
            deleteBtn->setStyleSheet("background-color: #FF4444; color: white;");
            QObject::connect(deleteBtn, &QPushButton::clicked, [=]() {
                QMessageBox::StandardButton reply = QMessageBox::question(
                    nullptr, "确认注销", "确定要注销用户 " + username + " 吗？此操作不可恢复！",
                    QMessageBox::Yes | QMessageBox::No
                );
                if (reply == QMessageBox::Yes) {
                    QSqlQuery deleteQuery;
                    deleteQuery.prepare("DELETE FROM t_user WHERE username = ?");
                    deleteQuery.addBindValue(username);
                    if (deleteQuery.exec()) {
                        usernameEdit->clear();
                        passwordEdit->clear();
                        infoWindow->close();
                        QMessageBox::information(nullptr, "注销成功", "用户 " + username + " 已成功注销！");
                    } else {
                        QMessageBox::critical(nullptr, "注销失败", deleteQuery.lastError().text());
                    }
                }
            });

            // 修改信息按钮
            QPushButton *changeBtn = new QPushButton("修改信息");
            changeBtn->setMinimumHeight(35);
            changeBtn->setCursor(Qt::PointingHandCursor);
            changeBtn->setStyleSheet("background-color: #4CAF50; color: white;");
            QObject::connect(changeBtn, &QPushButton::clicked, [=]() {
                // 弹出修改信息窗口
                QWidget *editWindow = new QWidget();
                editWindow->setWindowTitle("修改用户信息");
                editWindow->resize(350, 280);
                editWindow->setAttribute(Qt::WA_DeleteOnClose);

                QVBoxLayout *editLayout = new QVBoxLayout(editWindow);
                editLayout->setSpacing(15);
                editLayout->setContentsMargins(30, 30, 30, 30);

                QLabel *editTitle = new QLabel("修改用户信息");
                editTitle->setAlignment(Qt::AlignCenter);
                editTitle->setStyleSheet("font-size: 18px; font-weight: bold;");
                editLayout->addWidget(editTitle);

                QFormLayout *editFormLayout = new QFormLayout();
                editFormLayout->setSpacing(12);

                QLineEdit *newUsernameEdit = new QLineEdit();
                newUsernameEdit->setPlaceholderText("留空则不修改用户名");
                newUsernameEdit->setMinimumHeight(30);
                editFormLayout->addRow("新用户名:", newUsernameEdit);

                QLineEdit *newPasswordEdit = new QLineEdit();
                newPasswordEdit->setPlaceholderText("留空则不修改密码");
                newPasswordEdit->setEchoMode(QLineEdit::Password);
                newPasswordEdit->setMinimumHeight(30);
                editFormLayout->addRow("新密  码:", newPasswordEdit);

                editLayout->addLayout(editFormLayout);

                QHBoxLayout *editBtnLayout = new QHBoxLayout();
                editBtnLayout->setSpacing(10);

                QPushButton *confirmBtn = new QPushButton("确认修改");
                confirmBtn->setMinimumHeight(35);
                confirmBtn->setCursor(Qt::PointingHandCursor);
                confirmBtn->setStyleSheet("background-color: #4CAF50; color: white;");

                QPushButton *cancelBtn = new QPushButton("取消");
                cancelBtn->setMinimumHeight(35);
                cancelBtn->setCursor(Qt::PointingHandCursor);

                editBtnLayout->addWidget(confirmBtn);
                editBtnLayout->addWidget(cancelBtn);
                editLayout->addLayout(editBtnLayout);

                QObject::connect(cancelBtn, &QPushButton::clicked, editWindow, &QWidget::close);

                QObject::connect(confirmBtn, &QPushButton::clicked, [=]() {
                    QString newUsername = newUsernameEdit->text().trimmed();
                    QString newPassword = newPasswordEdit->text().trimmed();

                    if (newUsername.isEmpty() && newPassword.isEmpty()) {
                        QMessageBox::warning(editWindow, "提示", "请至少填写一项需要修改的内容");
                        return;
                    }

                    // 构建更新SQL
                    QString updateSql = "UPDATE t_user SET ";
                    bool hasUpdate = false;
                    if (!newUsername.isEmpty()) {
                        updateSql += "username = ?";
                        hasUpdate = true;
                    }
                    if (!newPassword.isEmpty()) {
                        if (hasUpdate) updateSql += ", ";
                        updateSql += "password = ?";
                    }
                    updateSql += " WHERE username = ? AND password = ?";

                    QSqlQuery updateQuery;
                    updateQuery.prepare(updateSql);
                    if (!newUsername.isEmpty()) updateQuery.addBindValue(newUsername);
                    if (!newPassword.isEmpty()) updateQuery.addBindValue(newPassword);
                    updateQuery.addBindValue(username);
                    updateQuery.addBindValue(password);

                    if (updateQuery.exec() && updateQuery.numRowsAffected() > 0) {
                        // 更新输入框显示
                        if (!newUsername.isEmpty()) usernameEdit->setText(newUsername);
                        if (!newPassword.isEmpty()) passwordEdit->setText(newPassword);
                        editWindow->close();
                        QMessageBox::information(nullptr, "修改成功", "用户信息已成功更新！");
                    } else {
                        QMessageBox::critical(editWindow, "修改失败", updateQuery.lastError().text());
                    }
                });

                editWindow->show();
            });

            // 关闭按钮
            QPushButton *closeBtn = new QPushButton("关闭");
            closeBtn->setMinimumHeight(35);
            closeBtn->setCursor(Qt::PointingHandCursor);
            QObject::connect(closeBtn, &QPushButton::clicked, infoWindow, &QWidget::close);

            actionLayout->addWidget(logoutBtn);
            actionLayout->addWidget(deleteBtn);
            actionLayout->addWidget(changeBtn);
            actionLayout->addWidget(closeBtn);
            infoLayout->addLayout(actionLayout);

            infoWindow->show();
        } else {
            QMessageBox::warning(nullptr, "登录失败", "用户名或密码错误");
        }
    });

    //TODO 注册按钮点击事件处理
    QObject::connect(registerBtn, &QPushButton::clicked, [=]() {
        QString username = usernameEdit->text();
        QString password = passwordEdit->text();
        if (username.isEmpty() || password.isEmpty()) {
            QMessageBox::warning(nullptr, "提示", "请输入用户名和密码");
            return;
        }
        //TODO 注册 将用户信息保存到数据库中
        QSqlQuery query;
        query.prepare("INSERT INTO t_user (username, password) VALUES (?, ?)");
        query.addBindValue(username);
        query.addBindValue(password);
        if (query.exec()) {
            QMessageBox::information(nullptr, "注册成功", "用户 " + username + " 注册成功！");
        } else {
            QMessageBox::critical(nullptr, "注册失败", query.lastError().text());
        }
    });

    window.show();

    return app.exec();// 执行应用程序
}
/*
- QApplication ：管理整个应用程序的生命周期
- QWidget ：所有界面组件的基类，可以作为窗口使用
- 事件循环 ： app.exec() 会让程序持续运行，等待用户操作（点击、输入等）
*/
