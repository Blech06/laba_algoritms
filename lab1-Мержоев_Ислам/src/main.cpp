#include <iostream>
#include <string>
#include <vector>
#include <clocale>
using namespace std;

class Dish {
private:
    string name;
    double price;
    int calories;
public:
    Dish(const string& n, double p, int cal)
        : name(n), price(p), calories(cal) {
        cout << "  Создано блюдо \"" << name << "\" ("
             << price << " руб., " << calories << " ккал)" << endl;
    }
    ~Dish() {
        cout << "  Удалено блюдо \"" << name << "\"" << endl;
    }
    string getName() const { return name; }
    double getPrice() const { return price; }
    void print() const {
        cout << "    - " << name << ": " << price << " руб., "
             << calories << " ккал" << endl;
    }
};

class Order {
private:
    int orderId;
    vector<Dish> dishes;          // композиция
    static int orderCount;
public:
    Order(int id) : orderId(id) {
        dishes.reserve(20);
        orderCount++;
        cout << "Создан заказ #" << orderId << endl;
    }

    Order(const Order&) = delete;
    Order& operator=(const Order&) = delete;

    Order(Order&& o) noexcept : orderId(o.orderId), dishes(std::move(o.dishes)) {
        o.orderId = 0;
    }

    ~Order() {
        if (orderId != 0) {
            cout << "Удалён заказ #" << orderId << endl;
            orderCount--;
        }
    }

    static int getOrderCount() { return orderCount; }

    void addDish(const string& n, double p, int cal) {
        dishes.emplace_back(n, p, cal);
    }

    double getTotalPrice() const {
        double sum = 0;
        for (const auto& d : dishes) sum += d.getPrice();
        return sum;
    }

    void print() const {
        cout << "  Заказ #" << orderId << " (сумма: " << getTotalPrice() << " руб.):\n";
        for (const auto& d : dishes) d.print();
    }

    int getId() const { return orderId; }
};

int Order::orderCount = 0;

class Restaurant {
private:
    string name;
    vector<Order*> orders;        // агрегация
    static Restaurant* instance;

    Restaurant(const string& n) : name(n) {
        cout << "Открыт ресторан \"" << name << "\"" << endl;
    }

public:
    Restaurant(const Restaurant&) = delete;
    Restaurant& operator=(const Restaurant&) = delete;

    static Restaurant* getInstance(const string& n = "Ресторан") {
        if (!instance) instance = new Restaurant(n);
        return instance;
    }

    static void destroyInstance() {
        delete instance;
        instance = nullptr;
    }

    ~Restaurant() {
        cout << "Закрыт ресторан \"" << name << "\"" << endl;
    }

    void addOrder(Order* o) {
        if (o) {
            orders.push_back(o);
            cout << "Заказ #" << o->getId() << " принят" << endl;
        }
    }

    void print() const {
        cout << "\nРесторан \"" << name << "\". Заказов: " << orders.size() << endl;
        for (auto* o : orders) if (o) o->print();
    }
};

Restaurant* Restaurant::instance = nullptr;

int main() {
    setlocale(LC_ALL, "Russian");
    cout << "=== Продвинутый уровень: Restaurant (Singleton) ===\n\n";

    Restaurant* rest = Restaurant::getInstance("Итальянский дворик");
    Restaurant* rest2 = Restaurant::getInstance();
    cout << "Один ресторан? " << (rest == rest2 ? "да" : "нет") << "\n\n";

    Order* o1 = new Order(1001);
    o1->addDish("Паста Карбонара", 450, 650);
    o1->addDish("Тирамису", 320, 420);

    Order* o2 = new Order(1002);
    o2->addDish("Пицца Маргарита", 550, 800);
    o2->addDish("Лазанья", 480, 720);
    o2->addDish("Капучино", 180, 50);

    rest->addOrder(o1);
    rest->addOrder(o2);
    rest->print();

    cout << "\nВсего заказов: " << Order::getOrderCount() << endl;

    Restaurant::destroyInstance();
    cout << "\nРесторан закрыт, заказы существуют:\n";
    o1->print();
    o2->print();

    delete o1;
    delete o2;
    cout << "\nЗаказов после удаления: " << Order::getOrderCount() << endl;

    return 0;
}
