#include "book.h"

Book::Book() : id(0), quantity(0) {}

Book::Book(int id, const std::string& title, const std::string& author, int quantity)
    : id(id), title(title), author(author), quantity(quantity) {}

int Book::getId() const { return id; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
int Book::getQuantity() const { return quantity; }

void Book::setId(int id) { this->id = id; }
void Book::setTitle(const std::string& title) { this->title = title; }
void Book::setAuthor(const std::string& author) { this->author = author; }
void Book::setQuantity(int quantity) { this->quantity = quantity; }

void Book::decreaseQuantity() { 
    if(quantity > 0) quantity--; 
}

void Book::increaseQuantity() { 
    quantity++; 
}