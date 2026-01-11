#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>
#include "book.h"
#include "user.h"
#include "borrowrecord.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_loginButton_clicked();
    void on_logoutButton_clicked();

    void on_addBookButton_clicked();
    void on_removeBookButton_clicked();
    void on_borrowBookButton_clicked();
    void on_showBooksButton_2_clicked();
    void on_returnBookButton_clicked();
    void on_addUserButton_clicked();
    void on_showBooksButton_clicked();
    void on_showMyBooksButton_clicked();
    void on_showRecordsButton_clicked();
    void on_timerTimeout();
    void updateUserBookList();


private:
    Ui::MainWindow *ui;
    
    std::vector<Book> books;
    std::vector<User> users;
    std::vector<BorrowRecord> borrowRecords;
    
    User* currentUser;
    int nextBookId;
    
    QTimer* timer;
    const int BORROW_TIME_MINUTES = 5;
    
    void initializeUsers();
    void updateBookList();
    void updateUserList();
    void updateBorrowRecords();
    void updateMyBooks();
    void updateStatus(const QString& message, bool isError = false);
    
    bool login(const QString& username, const QString& password);
    void logout();
    void addBook(const QString& title, const QString& author, int quantity);
    void removeBook(int bookId);
    void borrowBook(int bookId);
    void returnBook(int bookId);
    void addUser(const QString& username, const QString& password, const QString& role);
    
    Book* findBook(int bookId);
    User* findUser(const QString& username);
    BorrowRecord* findActiveBorrow(int bookId, const QString& username);
    std::vector<BorrowRecord*> getUserBorrows(const QString& username);
    
    void switchToLoginScreen();
    void switchToAdminScreen();
    void switchToUserScreen();
    
    void clearInputFields();
};

#endif // MAINWINDOW_H
