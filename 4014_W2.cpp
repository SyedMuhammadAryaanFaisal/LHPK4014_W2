//project: shopping cart and checkout.
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// Encapsulation
class Product {
private: 
 int id_;
 std::string name_;
 double price_;
public:
Product( int id, std:: string name, double price)
: id_(id), name_(std:: move (name)),price_(price >= 0.0 ? price : 0.0){}
int id() const { return id_; }
const std:: string& name() const{ return name_;}
double price() const{ return price_;}

};
