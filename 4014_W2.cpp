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
class CartItem{
    private:
          Product product_;
          int quantity_;
    public:
    CartItem(Product product, int quantity)
    : product_(std::move (product)), quantity_(quantity){}

    const Product& product() const { return product_; }
    void addQuantity(int amount) {
        quantity_+= amount;
    }
    double lineTotal(){
    return product_.price() * quantity_;
    }
};
class Discount {
    public:

    ~Discount()= default;
     virtual double apply (double subtotal) const =0;
     virtual std:: string description() const =0;

};
class Nodiscount : public Discount {
    public:
      double apply ( double subtotal) const override {
        return subtotal;
      }
      std::string description() const override{
        return "No discount available";
      }
};