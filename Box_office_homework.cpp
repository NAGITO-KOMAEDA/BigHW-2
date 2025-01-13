#include <iostream>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>
#include <string>
#include <windows.h>
#include <thread>
#include <chrono>
#include <cmath>

const int NOTUSED = system("color 05");

int menustate;
bool ismenuactive;

bool iscreated = false;

int QuantityOfBoxOffice = 0;
int QuantityOfClients = 0;

std::string ListOfProducts[] = { "Молоко", "Туалетная бумага", "Сметана", "Огурцы", "Помидоры", "Сыр", "Яйца", "Мука", "Сахар", "Сливки", "Соль", "Пищевая сода", "Кока-кола", "Конфеты", "Хлеб", "Сливочное масло", "Подсолнечное масло", "Растворимый кофе", "Чай чёрный", "Чай зелёный" };
std::string ListOfNames[] = { "Мария", "Анна", "Илья", "Ангелина", "Константин", "Михаил", "Надежда", "Дарья", "Ульяна", "Анастасия", "Артём", "Иван", "Дмитрий", "Клим", "Тимофей", "Виктор", "Ксения", "Марат", "Елизавета", "Георгий" };

std::random_device rd;
std::uniform_int_distribution<int> BoxOffice(1, 40);
std::uniform_int_distribution<int> Clients(5, 11);
std::uniform_int_distribution<int> Products(1, 15);
std::uniform_int_distribution<int> MassiveNumber(0, 19);
std::uniform_int_distribution<int> NameNumber(0, 19);
std::uniform_int_distribution<int> CassierEvents(0, 20);

void mainmenulogic();

class client {
private:
    std::string Cart[15] = {};
    int QuantityOfProducts = {};
    std::string client_name;
public:
    int get_products() {
        return QuantityOfProducts;
    }

    std::string get_element(int id) {
        return Cart[id];
    }

    void set_element(int id, std::string new_item) {
        Cart[id] = new_item;
    }

    void set_products(int new_products) {
        QuantityOfProducts = new_products;
    }

    std::string get_name() {
        return client_name;
    }

    void set_name(std::string new_name) {
        client_name = new_name;
    }

    void FullCart() {
        for (int i = 0; i < QuantityOfProducts; i++) {
            Cart[i] = ListOfProducts[MassiveNumber(rd)];
        }
    }
};

class Node {
public:
    client new_client;
    Node* prev, * next;

public:
    Node(client nclient) {
        this->new_client = nclient;
        this->prev = this->next = NULL;
    }
};

class LinkedList {
public:
    Node* head, * tail;

public:
    LinkedList() {
        this->head = this->tail = NULL;
    }
    Node* push_back(client nclient) {
        Node* ptr = new Node(nclient);

        ptr->prev = tail;
        if (tail != NULL)
            tail->next = ptr;
        if (head == NULL)
            head = ptr;
        tail = ptr;

        return ptr;
    }
};

class box_office {
private:
    int box_office_id;
    LinkedList queue;
    Node* pointer = queue.head;

    int CassierEventGenerated = {};
    int BoxOfficeBuyersCount = {};

    int index = 0;

public:
    box_office(int id, int buyers_count) {
        this->box_office_id = id;
        this->BoxOfficeBuyersCount = buyers_count;
    }

    int get_id() {
        return box_office_id;
    }

    int get_buyerscount() {
        return BoxOfficeBuyersCount;
    }

    void GenerateClients() {
        for (int i = 0; i < BoxOfficeBuyersCount; i++) {
            client New_Client;
            New_Client.set_name(ListOfNames[NameNumber(rd)]);
            New_Client.set_products(Products(rd));
            New_Client.FullCart();
            queue.push_back(New_Client);
        }
    }

    void GenerateRandomCassierEvent() {
        CassierEventGenerated = CassierEvents(rd);
    }

    void ScanProduct() {
        pointer->new_client.get_element(0);
    }

    void BoxOfficeProcess() {
        std::cout << "\nКасса" + std::to_string(box_office_id) << " работает ^_^\n";
        std::cout << "Очередь: \n";
        for (Node* ptr = queue.head; ptr != NULL; ptr = ptr->next) {
            std::cout << ptr->new_client.get_name() << " / Количество товаров в корзине: " << ptr->new_client.get_products() << std::endl;
        }
        std::cout << std::endl;
        for (Node* ptr = queue.head; ptr != NULL; ptr = ptr->next) {
            int CountProducts = ptr->new_client.get_products();
            index = 0;
            std::cout << ptr->new_client.get_name() << std::endl;
            while (index != CountProducts) {
                GenerateRandomCassierEvent();
                switch (CassierEventGenerated) {
                case 0:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 1:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 2:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 3:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 4:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 5:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 6:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 7:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 8:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 9:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 10:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 11:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 12:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 13:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 14:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 15:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 16:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 17:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 18:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 19:
                    std::cout << "Товар: " << ptr->new_client.get_element(index) << std::endl;
                    index++;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                case 20:
                    std::cout << "Двойное пробитие " << ptr->new_client.get_element(index) << std::endl;
                    std::cout << "Отмена " << ptr->new_client.get_element(index) << std::endl;
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    break;
                }

                if (index == CountProducts) {
                    std::cout << "СЛЕДУЮЩИЙ! НЕ ЗАДЕРЖИВАЙТЕ ОЧЕРЕДЬ! >.<\n\n";
                    break;
                }
            }
            int Timer = rand() % 3 + 1;
            std::this_thread::sleep_for(std::chrono::seconds(Timer));
        }
    }
};

std::vector<box_office> BoxOfficesInMarket;

void GenerateBoxOffices() {
    double QOfBO_Dinamically = QuantityOfBoxOffice;
    double QOfC_Dinamically = QuantityOfClients;

    for (int i = 0; i < QuantityOfBoxOffice; i++) {
        double QOnOneBO = QOfC_Dinamically / QOfBO_Dinamically;
        int cl = QOfC_Dinamically / QOfBO_Dinamically;
        if (QOfC_Dinamically - QOfBO_Dinamically * cl != 0) {
            QOnOneBO = ceil(QOnOneBO);
            QOfC_Dinamically -= QOnOneBO;
            QOfBO_Dinamically--;
        }
        else {
            QOnOneBO = floor(QOnOneBO);
            QOfC_Dinamically -= QOnOneBO;
            QOfBO_Dinamically--;
        }
        box_office NewBoxOffice(i + 1, QOnOneBO);
        BoxOfficesInMarket.push_back(NewBoxOffice);
    }
}

void random_decision() {
    QuantityOfBoxOffice = BoxOffice(rd);
    QuantityOfClients = Clients(rd);

    iscreated = true;
    GenerateBoxOffices();
    mainmenulogic();
}

void type_desicion() {
    while (true) {
        std::cout << "Введите количество касс: ";
        std::cin >> QuantityOfBoxOffice;
        while (true) {
            std::cout << "Введите количество клиентов (от 5 до 15): ";
            std::cin >> QuantityOfClients;
            if (QuantityOfClients < 5 or QuantityOfBoxOffice > 15) {
                std::cout << "Неверно, введите количество клиентов из заданного диапозона!" << std::endl;
                continue;
            }
            else {
                break;
            }
        }
        break;
    };

    std::cout << "\nДанные введены корректно\n";
    iscreated = true;
    system("pause");
    system("cls");

    GenerateBoxOffices();
    mainmenulogic();
}


void play() {
    if (iscreated) {
        system("cls");
        std::cout << "<Шестерочка>" << std::endl;
        for (int i = 0; i < BoxOfficesInMarket.size(); i++) {
            BoxOfficesInMarket[i].GenerateClients();
            BoxOfficesInMarket[i].BoxOfficeProcess();
        }

        std::cout << "Все клиенты обслужены, магазин закрывается! ~(^3^)~\n";
        BoxOfficesInMarket.clear();
        system("pause");
        system("cls");
        mainmenulogic();
    }
    else {
        std::cout << "\nСначала сгенерируйте данные для касс и количества клиентов UwU\n";
        system("pause");
        system("cls");
        mainmenulogic();
    }
}

int mainmenu() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "RUS");

    std::cout << "1. Задать значения рандомно\n";
    std::cout << "2. Задать значения самому\n";
    std::cout << "3. Открыть двери магазина <Шестерочка>\n";
    std::cout << "4. Выйти\n";

    std::cout << "Выберите опцию: ";
    std::cin >> menustate;

    return menustate;
}

void mainmenulogic() {
    ismenuactive = true;
    menustate = 0;

    if (ismenuactive) {
        mainmenu();
    }

    do
    {
        if (menustate != 0)
        {
            ismenuactive = false;
            switch (menustate)
            {
            case 1:
                system("cls");
                random_decision();
                break;
            case 2:
                system("cls");
                type_desicion();
                break;
            case 3:
                play();
                break;
            case 4:
                exit(true);
            default:
                std::cout << "Неправильно, выберите опцию из перечисленных!" << std::endl;
                system("pause");
                system("cls");
                menustate = 0;
                mainmenu();
            }
        }
    } while (true);
}

int main() {
    mainmenulogic();
}