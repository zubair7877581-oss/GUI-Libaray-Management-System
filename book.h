#ifndef BOOK_H
#define BOOK_H

#include <string>

class Book {
public:
    Book();
    Book(int id, const std::string& title, const std::string& author, int quantity);
    
    int getId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    int getQuantity() const;
    
    void setId(int id);
    void setTitle(const std::string& title);
    void setAuthor(const std::string& author);
    void setQuantity(int quantity);
    
    void decreaseQuantity();
    void increaseQuantity();

private:
    int id;
    std::string title;
    std::string author;
    int quantity;
};

#endif // BOOK_H