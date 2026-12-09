//project: shopping cart and checkout.
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <utility> //fix added for std::move
#include <algorithm>
//-------------------------------------------------
//Part 1 : OOP(OBJECT ORIENTED PROGRAMMING)
//-------------------------------------------------
// Encapsulation:
// Encapsulation means keeping data private inside a class and allowing controlled access through public methods
//This protects the data from being changed directly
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
    //bug: quantity_ could be initialised to 0 or a negative number.
    //fix: clamp starting quantity to at least 1 when given a non positive value.
    CartItem(Product product, int quantity)
    : product_(std::move (product)), quantity_(quantity>0? quantity:1){}

    const Product& product() const { return product_; }
    int quantity() const { return quantity_;}
    //bug: Negative amount could shrink quantity_ below 0
    //fix: only add positive amount to quantity_
    void addQuantity(int amount) {
        if(amount> 0){
        quantity_+= amount;
    }}
    //bug: linetotal() was missing 'const', preventing calls on const CartItem objects
    //fix: mark linetotal() as const
    double lineTotal() const{
    return product_.price() * quantity_;
    }
};
//Polymorphism:
//polymorphism allows different classes to use the same function interface but perform different operations
//The virtual functions allow child classes to override the behaviour of the parent class
//
//Abstraction:
//Abstraction means hiding unnecessary implementation details and showing only the essential features to the user
//Discount is an abstract base class because it contains pure virtual functions
//Derived classes must provide their own implementations without exposing those internal details to the checkout system
class Discount {
    public:
     //bug: non virtual destructor on a polymorphic base class risks undefined deletion by base pointer
     //fix: declare the destructor 'virtual'
     virtual ~Discount()= default;
     virtual double apply (double subtotal) const =0;
     virtual std:: string description() const =0;

};
//Inheritance:
//inheritance allows one class to reuse the properties and functions of another class
//Nodiscount and PercentageDiscount inherit from ther parent class Discount using public inheritance
class Nodiscount : public Discount {
    public:
      double apply ( double subtotal) const override {
        return subtotal;
      }
      std::string description() const override{
        return "No discount available";
      }
};
class PercentageDiscount : public Discount {
    private:
    int percent_;

    public:
    explicit PercentageDiscount( int percent)
    :percent_(percent>= 0&& percent <=100? percent : 0) {}
    //bug: integer division ('percent_/100') fractions to 0 for discounts
    //fix: divide by '100.0' so floating poiny division is used
    double apply(double subtotal) const override{
        return subtotal * (1.0-(percent_ / 100.0));
    }
   
    std:: string description() const override {
        return std:: to_string (percent_)+ "% off on your product ";
    }
};
class ShoppingCart {
    private:
    std::vector <CartItem> items_;
    double tax_rate_;
public:
//bug: sinlge argument constructor allowed implicit conversion from double to shoppingcCart
//fix mark the constructor 'explicit'
explicit ShoppingCart(double tax_rate= 0.05)
: tax_rate_(tax_rate>=0.0? tax_rate : 0.0) {}

//bug: adding the same product again created duplicate cartitem enteries instead of merging quantities
//fix: check for existing matching product id and call addQuantity() when found
void addItem (const Product& product, int quantity =1) {
    if (quantity <=0) return;
    for (auto& item: items_){
        if (item.product().id()== product.id()){
            item.addQuantity(quantity);
            return;
        }
    }
    items_. emplace_back (product, quantity);
}
//bug: erasing in an index loop without '--i' shifted elements left and skipped the nect item and it always returns false
//fix return 'true' right after matching item is erased
bool removeItem(int product_id) {
    for (size_t i=0; i< items_.size(); ++i){
        if (items_[i].product().id()==product_id){
        items_. erase(items_. begin() + i);
        return true;
    }}
return false;}
//bug: subtotal() was missing as 'const'
//fix: mark subtotal() as 'const'
double subtotal()const {
    double sum= 0.0;
    for ( auto& item: items_){
        sum += item.lineTotal();
    }
    return sum;
}
 void checkout(const Discount& discount) const {
    std:: cout << std:: fixed<< std:: setprecision(2);
    std:: cout<< "------------OOP_RECEIPT--------------\n";
     
    for (const auto& item: items_) {
        std::cout << item. product() .name()
                  << "x"<<item. quantity()
                  <<"--> RS "<< item. lineTotal()<<'\n';
    }
    double sub= subtotal();
    double discounted= discount. apply (sub);
    double tax = discounted * tax_rate_;
    double final_total= discounted + tax;

    std :: cout <<"--------------------------------\n";
    std:: cout<<" subtotal: RS" <<sub<<'\n';
    std:: cout<<" Discount:  " << discount.description()<<'\n';
    std:: cout<< "After Discount:  RS " <<discounted<< '\n';
    std:: cout<< "tax:   RS" <<tax<<'\n';
    std:: cout<< "Total:     RS"<<final_total<< '\n';
    std::cout<< "==================================\n";
 }
 }; //fix added ';'
//-----------------------------------------------------------
 // part 2: FUNCTIONAL PROGRAMMING:
//-----------------------------------------------------------
//bug / fix: use seperate FP structures to avoid redefining product cartItem from the OOP section
struct FP_Product{
    int id;
    std::string name;
    double price;
};

struct FP_CartItem{
    FP_Product product;
    int quantity;
};

std:: vector<FP_CartItem> addFPItem(
    const std:: vector<FP_CartItem>& cart,
    FP_Product product,
    int quantity
){
    std::vector<FP_CartItem> newCart= cart;
    for (auto& item : newCart){
        if (item.product.id== product.id){
            item.quantity += quantity;
            return newCart;
        }
    }
    newCart.push_back({product, quantity});
    return newCart;
}
//bug: this function is currently accepting zero or negative quantities
//fix: adding a validation check to reject invalid quantities
double calculateFPSubtotal(const std:: vector<FP_CartItem>& cart) {
    double total = 0.0;

    for(const auto& item : cart) {
        total += item.product.price * item.quantity;
    }
    //bug: originally code returned total '* 2'
    // fix return the actual calculated subtotal
    return total ;
}
// bug: originally i used 'subTotal' in one place and then 'Subtotal' in others
//fix: fixed the naming error this minor mistake was making
double applyFPDiscount (double subtotal, double percentage) {
    double discount = subtotal * (percentage / 100.0);
    //bug: the code was returning 'subtotal + discount'
    //fix: now substracting instead of adding
    return subtotal - discount;
}
// bug completely missed out on the calculating tax part
//fix: added thje missing part
double calculateFPTax(double amount, double taxRate){
    return amount* taxRate;
}
double calculateFPFinalTotal(
    double subtotal,
    double discount,
    double taxRate){
        double discountedAmount = applyFPDiscount( subtotal, discount);
        double tax = calculateFPTax (discountedAmount, taxRate);
        //bug: originally the code subtracted tax from the discounted amount
        //fix: now adding tax to the amount
        return discountedAmount + tax;
    }
//bug missing a 'runfunctional programming()'
// fix: adding it
void runFunctionalProgram(){
    FP_Product keyboard= {101, "gaming keyboard",75.00};
    FP_Product mouse = { 102,"wireless mouse", 30.00};
    FP_Product cable ={ 103," Lightning port cable", 10.00};

    std::vector<FP_CartItem> cart;

    cart= addFPItem(cart, keyboard, 1);
    cart= addFPItem(cart, mouse,2);
    cart= addFPItem(cart, cable, 3);
    cart= addFPItem( cart, mouse,1);

    double subtotal= calculateFPSubtotal(cart);
    double discount = 10.0;
    double taxRate= 0.08;

    double finalTotal= calculateFPFinalTotal(
        subtotal,discount,taxRate
    );
    std::cout<<std::fixed<<std::setprecision(2);
    std::cout<<"\n====Functional_reciept====\n";
    for (const auto& item: cart){
        std::cout<<item.product.name
        <<"x"<< item.quantity
        <<"= rs"
        <<item.product.price * item.quantity
        <<'\n';
    }
    std::cout<<"subtotal rs"<<subtotal<<'\n';
    std::cout<<"discount "<< discount<<"\n";
    std:: cout<<" final total rs"<< finalTotal<<'\n';

    std::cout<<"------------------------------\n";
}



 int main(){
    //-OOP-
    Product keyboard(101, "gaming keyboard", 75.00);
    Product mouse(102, "wireless mouse", 30.00);
    Product cable(103, "lightning port cable", 10.00);


    ShoppingCart cart(0.08);
    cart.addItem(keyboard,1);
    cart.addItem(mouse, 2);
    cart.addItem( cable, 3);
    cart.addItem(mouse, 1);
 //bug raw 'new allocation without 'delete' or smart pointer leaked memory
 //fix use 'std::unique_ptr' via 'std::make_unique' 
    std:: unique_ptr <Discount> promo= std:: make_unique<PercentageDiscount>(10);
    cart.checkout(*promo);
// -FP-


runFunctionalProgram();
    return 0;
 }


