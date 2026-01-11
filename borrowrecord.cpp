#include "borrowrecord.h"
#include <ctime>

BorrowRecord::BorrowRecord() : bookId(0), borrowTime(0), returnTime(0), returned(false) {}

BorrowRecord::BorrowRecord(int bookId, const std::string& username, time_t borrowTime)
    : bookId(bookId), username(username), borrowTime(borrowTime), returnTime(0), returned(false) {}

int BorrowRecord::getBookId() const { return bookId; }
std::string BorrowRecord::getUsername() const { return username; }
time_t BorrowRecord::getBorrowTime() const { return borrowTime; }
time_t BorrowRecord::getReturnTime() const { return returnTime; }
bool BorrowRecord::isReturned() const { return returned; }

void BorrowRecord::setBookId(int bookId) { this->bookId = bookId; }
void BorrowRecord::setUsername(const std::string& username) { this->username = username; }
void BorrowRecord::setBorrowTime(time_t borrowTime) { this->borrowTime = borrowTime; }
void BorrowRecord::setReturnTime(time_t returnTime) { this->returnTime = returnTime; }
void BorrowRecord::setReturned(bool returned) { this->returned = returned; }

void BorrowRecord::markReturned() {
    returned = true;
    returnTime = time(0);
}

double BorrowRecord::getBorrowDurationMinutes() const {
    if (!returned) {
        time_t now = time(0);
        return difftime(now, borrowTime) / 60.0;
    }
    return difftime(returnTime, borrowTime) / 60.0;
}

bool BorrowRecord::isOverdue(int maxMinutes) const {
    return getBorrowDurationMinutes() > maxMinutes;
}

double BorrowRecord::getRemainingMinutes(int maxMinutes) const {
    double elapsed = getBorrowDurationMinutes();
    return maxMinutes - elapsed;
}