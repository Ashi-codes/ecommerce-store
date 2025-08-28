#include <iostream>
#include <vector>
#include <string>
#include <limits>  // For numeric_limits
using namespace std;

class Product {
public:
    int productID;
    string name;
    string description; // Product description
    float price;

    Product(int id, string n, string desc, float p) 
        : productID(id), name(n), description(desc), price(p) {}
};

vector<Product> productCatalog = {
    Product(101, "Laptop", "A high-performance laptop with 16GB RAM and 512GB SSD.", 799.99),
    Product(102, "Smartphone", "A sleek smartphone with a 6.5-inch display and 128GB storage.", 499.99),
    Product(103, "Headphones", "Noise-cancelling headphones with premium sound quality.", 99.99),
    Product(104, "Tablet", "A portable tablet with a 10-inch screen and long battery life.", 199.99)
};

vector<Product> shoppingCart;
vector<vector<Product>> orderHistory; // To track order history

// Function to display simple product information
void displayProducts() {
    cout << "\nAvailable Products (Basic Info):\n";
    for (const auto& product : productCatalog) {
        cout << "ID: " << product.productID << ", Name: " << product.name << ", Price: $" << product.price << endl;
    }
}

// Function to display detailed product description
void viewProductDescription(int productID) {
    for (const auto& product : productCatalog) {
        if (product.productID == productID) {
            cout << "\nProduct Details:\n";
            cout << "Name: " << product.name << endl;
            cout << "Description: " << product.description << endl;
            cout << "Price: $" << product.price << endl;
            return;
        }
    }
    cout << "Product ID not found!\n";
}

// Add a product to the shopping cart
void addToCart(int productID) {
    for (const auto& product : productCatalog) {
        if (product.productID == productID) {
            shoppingCart.push_back(product);
            cout << product.name << " has been added to your cart.\n";
            return;
        }
    }
    cout << "Product ID not found!\n";
}

// Remove a product from the shopping cart
void removeFromCart(int productID) {
    for (auto it = shoppingCart.begin(); it != shoppingCart.end(); ++it) {
        if (it->productID == productID) {
            cout << it->name << " has been removed from your cart.\n";
            shoppingCart.erase(it);
            return;
        }
    }
    cout << "Product not found in cart!\n";
}

// Function to apply discounts (if applicable)
float applyDiscount(float total) {
    if (total > 500) {
        cout << "You qualify for a 10% discount!\n";
        return total * 0.90; // Apply 10% discount
    }
    return total;
}

// Display the shopping cart
void displayCart() {
    cout << "\nYour Shopping Cart:\n";
    if (shoppingCart.empty()) {
        cout << "Your cart is empty.\n";
        return;
    }
    float total = 0;
    for (const auto& product : shoppingCart) {
        cout << "Name: " << product.name << ", Price: $" << product.price << endl;
        total += product.price;
    }
    total = applyDiscount(total); // Apply discount if applicable
    cout << "Total: $" << total << endl;
}

// Add shopping cart to order history
void addToOrderHistory() {
    orderHistory.push_back(shoppingCart);
    shoppingCart.clear(); // Clear the cart after checkout
    cout << "Your order has been placed!\n";
}

// Checkout process
void checkout() {
    if (shoppingCart.empty()) {
        cout << "Your cart is empty. Please add items to proceed to checkout.\n";
        return;
    }
    displayCart();
    cout << "Proceeding to payment...\n";
    addToOrderHistory(); // Add cart to order history
}

// View order history
void viewOrderHistory() {
    if (orderHistory.empty()) {
        cout << "You have no order history.\n";
        return;
    }
    cout << "\nYour Order History:\n";
    for (size_t i = 0; i < orderHistory.size(); ++i) {
        cout << "Order " << i + 1 << ":\n";
        float total = 0;
        for (const auto& product : orderHistory[i]) {
            cout << "Name: " << product.name << ", Price: $" << product.price << endl;
            total += product.price;
        }
        total = applyDiscount(total); // Apply discount to orders
        cout << "Total: $" << total << endl;
    }
}

// Input validation function to ensure user input is valid
int getValidInput() {
    int choice;
    while (true) {
        cin >> choice;
        if (cin.fail()) {
            cin.clear(); // Clear error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignore invalid input
            cout << "Invalid input. Please enter a number: ";
        } else {
            return choice;
        }
    }
}

// Main program
int main() {
    int choice;
    int productID;
    while (true) {
        cout << "\n------ E-Commerce Store ------\n";
        cout << "1. View Products (Basic Info)\n";
        cout << "2. View Product Description\n";
        cout << "3. Add to Cart\n";
        cout << "4. Remove from Cart\n";
        cout << "5. View Cart\n";
        cout << "6. Checkout\n";
        cout << "7. View Order History\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        choice = getValidInput(); // Ensures the choice is a valid integer

        switch (choice) {
            case 1:
                displayProducts();
                break;
            case 2:
                cout << "Enter product ID to view details: ";
                productID = getValidInput();
                viewProductDescription(productID);
                break;
            case 3:
                cout << "Enter product ID to add to cart: ";
                productID = getValidInput(); // Ensures the product ID is valid
                addToCart(productID);
                break;
            case 4:
                cout << "Enter product ID to remove from cart: ";
                productID = getValidInput();
                removeFromCart(productID);
                break;
            case 5:
                displayCart();
                break;
            case 6:
                checkout();
                break;
            case 7:
                viewOrderHistory();
                break;
            case 8:
                cout << "Thank you for visiting the store!\n";
                return 0;
            default:
                cout << "Invalid choice, please try again.\n";
        }
    }
}