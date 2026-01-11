#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QTimer>
#include <QDateTime>
#include <QListWidgetItem>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentUser(nullptr)
    , nextBookId(1) {

    ui->setupUi(this);

    // Initialize timer for updating times
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::on_timerTimeout);
    timer->start(10000); // Update every 10 seconds

    // Initialize users
    initializeUsers();

    // Setup initial screen
    switchToLoginScreen();

    // Setup table properties
    ui->booksTable->setColumnCount(5);
    ui->booksTable->setHorizontalHeaderLabels({"ID", "Title", "Author", "Available", "Status"});
    ui->booksTable->horizontalHeader()->setStretchLastSection(true);

    ui->booksTable_2->setColumnCount(5);  // ADD THIS LINE
    ui->booksTable_2->setHorizontalHeaderLabels({"ID", "Title", "Author", "Available", "Status"});  // ADD THIS LINE
    ui->booksTable_2->horizontalHeader()->setStretchLastSection(true);  // ADD THIS LINE

    ui->myBooksTable->setColumnCount(4);
    ui->myBooksTable->setHorizontalHeaderLabels({"ID", "Title", "Time Left", "Status"});
    ui->myBooksTable->horizontalHeader()->setStretchLastSection(true);

    ui->recordsTable->setColumnCount(5);
    ui->recordsTable->setHorizontalHeaderLabels({"User", "Book ID", "Borrow Time", "Returned", "Status"});
    ui->recordsTable->horizontalHeader()->setStretchLastSection(true);


}
MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::initializeUsers() {
    users.push_back(User("admin", "admin123", "admin"));
    users.push_back(User("user", "user123", "user"));
}

void MainWindow::on_loginButton_clicked() {
    QString username = ui->usernameInput->text();
    QString password = ui->passwordInput->text();
    
    if (login(username, password)) {
        if (currentUser->isAdmin()) {
            switchToAdminScreen();
            updateBookList();
            updateUserList();
        } else {
            switchToUserScreen();
            updateBookList();
            updateMyBooks();
        }
        updateStatus("Login successful! Welcome " + username);
    } else {
        updateStatus("Invalid username or password!", true);
    }
}

void MainWindow::on_logoutButton_clicked() {
    logout();
    switchToLoginScreen();
    updateStatus("Logged out successfully");
}


bool MainWindow::login(const QString& username, const QString& password) {
    for (auto& user : users) {
        if (user.getUsername() == username.toStdString() && 
            user.getPassword() == password.toStdString()) {
            currentUser = &user;
            return true;
        }
    }
    return false;
}

void MainWindow::logout() {
    currentUser = nullptr;
}

void MainWindow::on_addBookButton_clicked() {
    if (!currentUser || !currentUser->isAdmin()) {
        QMessageBox::warning(this, "Access Denied", "Only admins can add books!");
        return;
    }
    
    QString title = ui->bookTitleInput->text();
    QString author = ui->bookAuthorInput->text();
    int quantity = ui->bookQuantityInput->value();
    
    if (title.isEmpty() || author.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please fill all fields!");
        return;
    }
    
    addBook(title, author, quantity);
    updateBookList();
    clearInputFields();
}

void MainWindow::addBook(const QString& title, const QString& author, int quantity) {
    books.push_back(Book(nextBookId++, title.toStdString(), author.toStdString(), quantity));
    updateStatus("Book added successfully!");
}

void MainWindow::on_removeBookButton_clicked() {
    if (!currentUser || !currentUser->isAdmin()) {
        QMessageBox::warning(this, "Access Denied", "Only admins can remove books!");
        return;
    }
    
    QList<QTableWidgetItem*> selected = ui->booksTable->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Selection Error", "Please select a book to remove!");
        return;
    }
    
    int bookId = selected.first()->text().toInt();
    removeBook(bookId);
    updateBookList();
}
void MainWindow::updateUserBookList() {
    // userBooksTable (Browse Books ٹیب میں) کو update کریں
    ui->booksTable_2->setRowCount(books.size());

    for (size_t i = 0; i < books.size(); ++i) {
        const Book& book = books[i];
        ui->booksTable_2->setItem(i, 0, new QTableWidgetItem(QString::number(book.getId())));
        ui->booksTable_2->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(book.getTitle())));
        ui->booksTable_2->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(book.getAuthor())));
        ui->booksTable_2->setItem(i, 3, new QTableWidgetItem(QString::number(book.getQuantity())));

        // Status column - check if user has already borrowed this book
        if (book.getQuantity() > 0) {
            if (currentUser && findActiveBorrow(book.getId(), currentUser->getUsername().c_str())) {
                ui->booksTable_2->setItem(i, 4, new QTableWidgetItem("Already Borrowed"));
                ui->booksTable_2->item(i, 4)->setForeground(Qt::darkYellow);
            } else {
                ui->booksTable_2->setItem(i, 4, new QTableWidgetItem("Available"));
                ui->booksTable_2->item(i, 4)->setForeground(Qt::darkGreen);
            }
        } else {
            ui->booksTable_2->setItem(i, 4, new QTableWidgetItem("Out of Stock"));
            ui->booksTable_2->item(i, 4)->setForeground(Qt::red);
        }
    }
}
void MainWindow::removeBook(int bookId) {
    for (auto it = books.begin(); it != books.end(); ++it) {
        if (it->getId() == bookId) {
            books.erase(it);
            updateStatus("Book removed successfully!");
            return;
        }
    }
    updateStatus("Book not found!", true);
}
void MainWindow::on_showBooksButton_2_clicked() {
    updateUserBookList();
}
void MainWindow::on_borrowBookButton_clicked() {
    // booksTable_2 سے selection لیں
    QList<QTableWidgetItem*> selected = ui->booksTable_2->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Selection Error", "Please select a book to borrow!");
        return;
    }

    int bookId = selected.first()->text().toInt();
    borrowBook(bookId);
    updateBookList();  // اب یہ دونوں tables کو update کرے گا
    updateMyBooks();
}

void MainWindow::borrowBook(int bookId) {
    Book* book = findBook(bookId);
    if (!book) {
        updateStatus("Book not found!", true);
        return;
    }
    
    if (book->getQuantity() <= 0) {
        updateStatus("All copies of this book are borrowed!", true);
        return;
    }
    
    // Check if user already has this book
    if (findActiveBorrow(bookId, currentUser->getUsername().c_str())) {
        updateStatus("You have already borrowed this book!", true);
        return;
    }
    
    book->decreaseQuantity();
    borrowRecords.push_back(BorrowRecord(bookId, currentUser->getUsername(), time(0)));
    
    updateStatus("Book borrowed successfully! Return within " + 
                 QString::number(BORROW_TIME_MINUTES) + " minutes");
}

void MainWindow::on_returnBookButton_clicked() {
    QList<QTableWidgetItem*> selected = ui->myBooksTable->selectedItems();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Selection Error", "Please select a book to return!");
        return;
    }
    
    int bookId = selected.first()->text().toInt();
    returnBook(bookId);
    updateBookList();
    updateMyBooks();
}

void MainWindow::returnBook(int bookId) {
    BorrowRecord* record = findActiveBorrow(bookId, currentUser->getUsername().c_str());
    if (!record) {
        updateStatus("No active borrow record found!", true);
        return;
    }
    
    Book* book = findBook(bookId);
    if (book) {
        book->increaseQuantity();
    }
    
    record->markReturned();
    
    double borrowMinutes = record->getBorrowDurationMinutes();
    QString message = "Book returned successfully!\n";
    message += "Total borrow time: " + QString::number(borrowMinutes, 'f', 2) + " minutes\n";
    
    if (borrowMinutes > BORROW_TIME_MINUTES) {
        message += "⚠️ Book was returned " + QString::number(borrowMinutes - BORROW_TIME_MINUTES, 'f', 2) + 
                  " minutes late!\nBut don't worry, you can still return books after deadline!";
    } else {
        message += "✅ Great! You returned the book on time!";
    }
    
    QMessageBox::information(this, "Book Returned", message);
    updateStatus("Book returned successfully!");
}

void MainWindow::on_addUserButton_clicked() {
    if (!currentUser || !currentUser->isAdmin()) {
        QMessageBox::warning(this, "Access Denied", "Only admins can add users!");
        return;
    }
    
    QString username = ui->newUsernameInput->text();
    QString password = ui->newPasswordInput->text();
    QString role = ui->roleComboBox->currentText();
    
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please fill all fields!");
        return;
    }
    
    addUser(username, password, role);
    updateUserList();
    ui->newUsernameInput->clear();
    ui->newPasswordInput->clear();
}

void MainWindow::addUser(const QString& username, const QString& password, const QString& role) {
    users.push_back(User(username.toStdString(), password.toStdString(), role.toStdString()));
    updateStatus("User added successfully!");
}

void MainWindow::on_showBooksButton_clicked() {
    updateBookList();
}

void MainWindow::on_showMyBooksButton_clicked() {
    updateMyBooks();
}

void MainWindow::on_showRecordsButton_clicked() {
    updateBorrowRecords();
}

void MainWindow::updateBookList() {
    // Admin table update
    ui->booksTable->setRowCount(books.size());

    // اگر user books table موجود ہے تو اسے بھی update کریں
    if (ui->booksTable_2) {
        ui->booksTable_2->setRowCount(books.size());
    }

    for (size_t i = 0; i < books.size(); ++i) {
        const Book& book = books[i];

        // Admin table (booksTable)
        ui->booksTable->setItem(i, 0, new QTableWidgetItem(QString::number(book.getId())));
        ui->booksTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(book.getTitle())));
        ui->booksTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(book.getAuthor())));
        ui->booksTable->setItem(i, 3, new QTableWidgetItem(QString::number(book.getQuantity())));

        // Admin table status
        if (book.getQuantity() > 0) {
            ui->booksTable->setItem(i, 4, new QTableWidgetItem("Available"));
            ui->booksTable->item(i, 4)->setForeground(Qt::darkGreen);
        } else {
            ui->booksTable->setItem(i, 4, new QTableWidgetItem("Out of Stock"));
            ui->booksTable->item(i, 4)->setForeground(Qt::red);
        }

        // User table (booksTable_2) - اگر موجود ہے
        if (ui->booksTable_2) {
            ui->booksTable_2->setItem(i, 0, new QTableWidgetItem(QString::number(book.getId())));
            ui->booksTable_2->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(book.getTitle())));
            ui->booksTable_2->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(book.getAuthor())));
            ui->booksTable_2->setItem(i, 3, new QTableWidgetItem(QString::number(book.getQuantity())));

            // User table status - check if user has already borrowed this book
            if (book.getQuantity() > 0) {
                if (currentUser && findActiveBorrow(book.getId(), currentUser->getUsername().c_str())) {
                    ui->booksTable_2->setItem(i, 4, new QTableWidgetItem("Already Borrowed"));
                    ui->booksTable_2->item(i, 4)->setForeground(Qt::darkYellow);
                } else {
                    ui->booksTable_2->setItem(i, 4, new QTableWidgetItem("Available"));
                    ui->booksTable_2->item(i, 4)->setForeground(Qt::darkGreen);
                }
            } else {
                ui->booksTable_2->setItem(i, 4, new QTableWidgetItem("Out of Stock"));
                ui->booksTable_2->item(i, 4)->setForeground(Qt::red);
            }
        }
    }
}
void MainWindow::updateMyBooks() {
    std::vector<BorrowRecord*> userBorrows = getUserBorrows(currentUser->getUsername().c_str());
    ui->myBooksTable->setRowCount(userBorrows.size());
    
    for (size_t i = 0; i < userBorrows.size(); ++i) {
        BorrowRecord* record = userBorrows[i];
        Book* book = findBook(record->getBookId());
        
        if (book) {
            ui->myBooksTable->setItem(i, 0, new QTableWidgetItem(QString::number(book->getId())));
            ui->myBooksTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(book->getTitle())));
            
            double remaining = record->getRemainingMinutes(BORROW_TIME_MINUTES);
            if (remaining > 0) {
                ui->myBooksTable->setItem(i, 2, new QTableWidgetItem(QString::number(remaining, 'f', 2) + " min"));
                ui->myBooksTable->item(i, 2)->setForeground(Qt::darkGreen);
                ui->myBooksTable->setItem(i, 3, new QTableWidgetItem("Active"));
            } else {
                ui->myBooksTable->setItem(i, 2, new QTableWidgetItem(QString::number(-remaining, 'f', 2) + " min late"));
                ui->myBooksTable->item(i, 2)->setForeground(Qt::red);
                ui->myBooksTable->setItem(i, 3, new QTableWidgetItem("Overdue ⚠️"));
            }
        }
    }
}

void MainWindow::updateBorrowRecords() {
    ui->recordsTable->setRowCount(borrowRecords.size());
    
    for (size_t i = 0; i < borrowRecords.size(); ++i) {
        const BorrowRecord& record = borrowRecords[i];
        
        ui->recordsTable->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(record.getUsername())));
        ui->recordsTable->setItem(i, 1, new QTableWidgetItem(QString::number(record.getBookId())));
        
        QDateTime borrowTime = QDateTime::fromSecsSinceEpoch(record.getBorrowTime());
        ui->recordsTable->setItem(i, 2, new QTableWidgetItem(borrowTime.toString("yyyy-MM-dd hh:mm:ss")));
        
        ui->recordsTable->setItem(i, 3, new QTableWidgetItem(record.isReturned() ? "Yes" : "No"));
        
        if (!record.isReturned() && record.isOverdue(BORROW_TIME_MINUTES)) {
            ui->recordsTable->setItem(i, 4, new QTableWidgetItem("Overdue ⚠️"));
            ui->recordsTable->item(i, 4)->setForeground(Qt::red);
        } else {
            ui->recordsTable->setItem(i, 4, new QTableWidgetItem("Active"));
        }
    }
}

void MainWindow::updateUserList() {
    ui->usersList->clear();
    for (const auto& user : users) {
        QString itemText = QString::fromStdString(user.getUsername()) + 
                          " (" + QString::fromStdString(user.getRole()) + ")";
        ui->usersList->addItem(itemText);
    }
}

void MainWindow::updateStatus(const QString& message, bool isError) {
    ui->statusLabel->setText(message);
    if (isError) {
        ui->statusLabel->setStyleSheet("color: red; font-weight: bold;");
    } else {
        ui->statusLabel->setStyleSheet("color: green; font-weight: bold;");
    }
}

Book* MainWindow::findBook(int bookId) {
    for (auto& book : books) {
        if (book.getId() == bookId) {
            return &book;
        }
    }
    return nullptr;
}

User* MainWindow::findUser(const QString& username) {
    for (auto& user : users) {
        if (user.getUsername() == username.toStdString()) {
            return &user;
        }
    }
    return nullptr;
}

BorrowRecord* MainWindow::findActiveBorrow(int bookId, const QString& username) {
    for (auto& record : borrowRecords) {
        if (record.getBookId() == bookId && 
            record.getUsername() == username.toStdString() && 
            !record.isReturned()) {
            return &record;
        }
    }
    return nullptr;
}

std::vector<BorrowRecord*> MainWindow::getUserBorrows(const QString& username) {
    std::vector<BorrowRecord*> result;
    for (auto& record : borrowRecords) {
        if (record.getUsername() == username.toStdString() && !record.isReturned()) {
            result.push_back(&record);
        }
    }
    return result;
}

void MainWindow::switchToLoginScreen() {
    ui->stackedWidget->setCurrentIndex(0);
    ui->usernameInput->clear();
    ui->passwordInput->clear();
}

void MainWindow::switchToAdminScreen() {
    ui->stackedWidget->setCurrentIndex(1);
    ui->welcomeLabel->setText("Welcome Admin: " + QString::fromStdString(currentUser->getUsername()));
}

void MainWindow::switchToUserScreen() {
    ui->stackedWidget->setCurrentIndex(2);
    ui->userWelcomeLabel->setText("Welcome: " + QString::fromStdString(currentUser->getUsername()));
    ui->timeLimitLabel->setText("Borrow Time Limit: " + QString::number(BORROW_TIME_MINUTES) + " minutes");

    // Update user's books list
    updateUserBookList();  // ADD THIS LINE
    updateMyBooks();
}

void MainWindow::clearInputFields() {
    ui->bookTitleInput->clear();
    ui->bookAuthorInput->clear();
    ui->bookQuantityInput->setValue(1);
}

void MainWindow::on_timerTimeout() {
    if (currentUser && !currentUser->isAdmin()) {
        updateMyBooks();
    }
}
