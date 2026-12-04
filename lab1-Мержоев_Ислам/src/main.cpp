#include <iostream>
#include <string>
#include <vector>
#include <clocale>
using namespace std;

// ==================== БАЗОВЫЙ УРОВЕНЬ ====================
// Композиция: University (целое) + Faculty (часть)

class Faculty {
private:
    string name;
    int departments;
public:
    Faculty(const string& n = "", int deps = 0)
        : name(n), departments(deps) {
        cout << "Создан факультет \"" << name
             << "\" (" << departments << " кафедр)" << endl;
    }
    ~Faculty() {
        cout << "Удалён факультет \"" << name << "\"" << endl;
    }
    void print() const {
        cout << "  - " << name << ": " << departments << " кафедр" << endl;
    }
    string getName() const { return name; }
};

class University {
private:
    string name;
    vector<Faculty> faculties;   // композиция
public:
    University(const string& n) : name(n) {
        faculties.reserve(10);
        cout << "Создан университет \"" << name << "\"" << endl;
    }
    ~University() {
        cout << "Уничтожен университет \"" << name << "\"" << endl;
    }
    void addFaculty(const string& facName, int deps) {
        faculties.emplace_back(facName, deps);
    }
    void print() const {
        cout << "\nУниверситет \"" << name << "\" содержит факультеты:" << endl;
        for (const auto& f : faculties) f.print();
    }
    int getFacultyCount() const { return (int)faculties.size(); }
};

// ==================== СРЕДНИЙ УРОВЕНЬ ====================
// Агрегация: Playlist (целое) + Song (часть) + статический счётчик

class Song {
private:
    string title;
    string artist;
    int duration;
    static int songCount;
public:
    Song(const string& t, const string& a, int dur)
        : title(t), artist(a), duration(dur) {
        songCount++;
        cout << "Создана песня \"" << title << "\" (" << artist
             << ", " << duration << " сек)" << endl;
    }
    ~Song() {
        songCount--;
        cout << "Удалена песня \"" << title << "\"" << endl;
    }
    static int getCount() { return songCount; }
    string getTitle() const { return title; }
    void print() const {
        cout << "  - \"" << title << "\", " << artist
             << ", " << duration << " сек" << endl;
    }
};

int Song::songCount = 0;

class Playlist {
private:
    string name;
    vector<Song*> songs;   // агрегация (указатели)
public:
    Playlist(const string& n) : name(n) {
        cout << "Создан плейлист \"" << name << "\"" << endl;
    }
    ~Playlist() {
        cout << "Удалён плейлист \"" << name << "\"" << endl;
    }
    void addSong(Song* s) {
        if (s) {
            songs.push_back(s);
            cout << "Песня \"" << s->getTitle()
                 << "\" добавлена в плейлист" << endl;
        }
    }
    void print() const {
        cout << "\nПлейлист \"" << name << "\" (" << songs.size() << " треков):\n";
        for (auto* s : songs) if (s) s->print();
    }
};

// ==================== ПРОДВИНУТЫЙ УРОВЕНЬ ====================
// Restaurant (Singleton) + Order (агрегация) + Dish (композиция)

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

// ==================== MAIN ====================

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "=== БАЗОВЫЙ УРОВЕНЬ: Композиция University — Faculty ===\n\n";
    {
        University uni("СКФУ");
        uni.addFaculty("Институт математики и ИТ", 5);
        uni.addFaculty("Институт перспективной инженерии", 4);
        uni.addFaculty("Юридический институт", 3);
        uni.print();
        cout << "Всего факультетов: " << uni.getFacultyCount() << "\n\n";
    }
    cout << "Университет уничтожен, факультеты тоже удалены.\n\n";

    cout << "=== СРЕДНИЙ УРОВЕНЬ: Агрегация Playlist — Song ===\n\n";
    Song s1("Bohemian Rhapsody", "Queen", 354);
    Song s2("Imagine", "John Lennon", 183);
    Song s3("Billie Jean", "Michael Jackson", 294);
    cout << "\nВсего песен: " << Song::getCount() << "\n\n";
    {
        Playlist pl("Классика рока");
        pl.addSong(&s1);
        pl.addSong(&s2);
        pl.print();
    }
    cout << "\nПосле удаления плейлиста песни существуют:\n";
    s1.print(); s2.print(); s3.print();
    cout << "\nВсего песен: " << Song::getCount() << "\n\n";

    cout << "=== ПРОДВИНУТЫЙ УРОВЕНЬ: Restaurant (Singleton) ===\n\n";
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
