#ifndef BORROWRECORD_H
#define BORROWRECORD_H

#include <string>
#include <ctime>

class BorrowRecord {
public:
    BorrowRecord();
    BorrowRecord(int bookId, const std::string& username, time_t borrowTime);
    
    int getBookId() const;
    std::string getUsername() const;
    time_t getBorrowTime() const;
    time_t getReturnTime() const;
    bool isReturned() const;
    
    void setBookId(int bookId);
    void setUsername(const std::string& username);
    void setBorrowTime(time_t borrowTime);
    void setReturnTime(time_t returnTime);
    void setReturned(bool returned);
    
    void markReturned();
    double getBorrowDurationMinutes() const;
    bool isOverdue(int maxMinutes) const;
    double getRemainingMinutes(int maxMinutes) const;

private:
    int bookId;
    std::string username;
    time_t borrowTime;
    time_t returnTime;
    bool returned;
};

#endif // BORROWRECORD_H