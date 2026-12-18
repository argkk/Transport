#include <iostream>
#include <vector>
#include <string>
#include <clocale>

using namespace std;

enum AccountStatus {
    Unpaid,
    Paid
};

class Service {
public:
    int id;
    string name;
    double cost;

    Service(int i, string n, double c) {
        id = i;
        name = n;
        cost = c;
    }

    void print() {
        cout << id << ". " << name << " - " << cost << " руб./мес." << endl;
    }
};


class CallRecord {
public:
    int id;
    string date;
    int minutes;
    double cost;
    string number;

    CallRecord(int i, string d, int m, double c, string num) {
        id = i;
        date = d;
        minutes = m;
        cost = c;
        number = num;
    }

    void print() {
        cout << date << " | " << number << " | " << minutes << " мин. | " << cost << " руб." << endl;
    }
};


class Account {
public:
    int id;
    string date;
    double callsCost;
    double servicesCost;
    AccountStatus status;
    vector<CallRecord> calls;

    Account(int i, string d) {
        id = i;
        date = d;
        callsCost = 0;
        servicesCost = 0;
        status = Unpaid;
    }

    double getTotal() {
        return callsCost + servicesCost;
    }

    void addCall(CallRecord call) {
        calls.push_back(call);
        callsCost += call.cost;
    }

    void calcServices(vector<Service> services) {
        servicesCost = 0;
        for (int i = 0; i < services.size(); i++) {
            servicesCost += services[i].cost;
        }
    }

    void markPaid() {
        status = Paid;
    }

    void print() {
        cout << "Счет №" << id << " (" << date << ") | Разговоры: " << callsCost
             << " | Услуги: " << servicesCost << " | Итого: " << getTotal() << " руб. | ";
        if (status == Paid)
            cout << "Оплачен" << endl;
        else
            cout << "Не оплачен" << endl;
    }
};

class Payment {
public:
    int id;
    string date;
    double amount;
    string method;

    Payment(int i, string d, double a, string m) {
        id = i;
        date = d;
        amount = a;
        method = m;
    }

    bool process(Account &acc) {
        if (acc.status == Paid) {
            return false;
        }
        if (amount < acc.getTotal()) {
            return false;
        }
        acc.markPaid();
        return true;
    }
};

class Person {
protected:
    string fullName;

public:
    Person(string name) {
        fullName = name;
    }

    string getFullName() {
        return fullName;
    }
};

class Subscriber : public Person {
public:
    int id;
    string phone;
    bool isBlocked;
    vector<Service> services;
    vector<Account> accounts;

    Subscriber(int i, string name, string ph) : Person(name) {
        id = i;
        phone = ph;
        isBlocked = false;
    }

    void connectService(Service s) {
        for (int i = 0; i < services.size(); i++) {
            if (services[i].id == s.id) return;
        }
        services.push_back(s);
    }

    void block() {
        isBlocked = true;
    }

    void unblock() {
        isBlocked = false;
    }

    void print() {
        cout << "[" << id << "] " << fullName << " | Тел.: " << phone << " | ";
        if (isBlocked)
            cout << "ЗАБЛОКИРОВАН";
        else
            cout << "Активен";
        cout << " | Услуг: " << services.size() << endl;
    }
};

class Administrator : public Person {
public:
    int adminId;

    Administrator(int i, string name) : Person(name) {
        adminId = i;
    }

    Subscriber connectSubscriber(int i, string name, string phone) {
        return Subscriber(i, name, phone);
    }

    void blockSubscriber(Subscriber &s) {
        s.block();
    }

    void showUnpaidAccounts(vector<Subscriber> &subs) {
        bool found = false;
        for (int i = 0; i < subs.size(); i++) {
            for (int j = 0; j < subs[i].accounts.size(); j++) {
                if (subs[i].accounts[j].status == Unpaid) {
                    cout << subs[i].getFullName() << " -> ";
                    subs[i].accounts[j].print();
                    found = true;
                }
            }
        }
        if (!found) {
            cout << "Неоплаченных счетов нет." << endl;
        }
    }
};

int findSubscriber(vector<Subscriber> &subs, int id) {
    for (int i = 0; i < subs.size(); i++) {
        if (subs[i].id == id) return i;
    }
    return -1;
}

int main() {
    system("chcp 65001 > nul");


    Administrator admin(1, "Барышев А.А.");
    vector<Subscriber> subs;

    vector<Service> allServices;
    allServices.push_back(Service(1, "Безлимитный интернет", 25.0));
    allServices.push_back(Service(2, "Определитель номера", 5.5));
    allServices.push_back(Service(3, "Голосовая почта", 4.0));
    allServices.push_back(Service(4, "Международная связь", 15.0));

    int nextSubId = 1;
    int nextAccId = 1;
    int nextCallId = 1;
    int nextPayId = 1;

    Subscriber demo = admin.connectSubscriber(nextSubId++, "Сетая София Александровна.", "+375291112233");
    demo.connectService(allServices[0]);
    Account demoAcc(nextAccId++, "17.12.2026");
    demoAcc.addCall(CallRecord(nextCallId++, "17.12.2026", 10, 3.0, "+375297778899"));
    demoAcc.calcServices(demo.services);
    demo.accounts.push_back(demoAcc);
    subs.push_back(demo);

    int choice = 0;

    while (choice != 8) {
        cout << "\n--- Телефонная станция ---" << endl;
        cout << "1 - Подключить абонента" << endl;
        cout << "2 - Список абонентов" << endl;
        cout << "3 - Подключить услугу абоненту" << endl;
        cout << "4 - Добавить разговор и выставить счет" << endl;
        cout << "5 - Оплатить счет" << endl;
        cout << "6 - Посмотреть неоплаченные счета" << endl;
        cout << "7 - Заблокировать абонента" << endl;
        cout << "8 - Выход" << endl;
        cout << "Выберите пункт: ";

        if (!(cin >> choice)) {
            cout << "Ошибка ввода! Введите число." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');

        switch (choice) {
        case 1: {
            string name, phone;
            cout << "Введите ФИО: ";
            getline(cin, name);
            cout << "Введите телефон: ";
            getline(cin, phone);
            subs.push_back(admin.connectSubscriber(nextSubId++, name, phone));
            cout << "Абонент добавлен." << endl;
            break;
        }
        case 2: {
            if (subs.empty()) {
                cout << "Список пуст." << endl;
            } else {
                for (int i = 0; i < subs.size(); i++) {
                    subs[i].print();
                }
            }
            break;
        }
        case 3: {
            if (subs.empty()) {
                cout << "Сначала добавьте абонента." << endl;
                break;
            }
            for (int i = 0; i < subs.size(); i++) subs[i].print();

            int id;
            cout << "Введите ID абонента: ";
            cin >> id;
            int idx = findSubscriber(subs, id);
            if (idx == -1) {
                cout << "Абонент не найден." << endl;
                break;
            }

            cout << "Доступные услуги:" << endl;
            for (int i = 0; i < allServices.size(); i++) allServices[i].print();

            int sId;
            cout << "Введите ID услуги: ";
            cin >> sId;
            bool ok = false;
            for (int i = 0; i < allServices.size(); i++) {
                if (allServices[i].id == sId) {
                    subs[idx].connectService(allServices[i]);
                    cout << "Услуга подключена." << endl;
                    ok = true;
                    break;
                }
            }
            if (!ok) cout << "Услуга не найдена." << endl;
            break;
        }
        case 4: {
            if (subs.empty()) {
                cout << "Сначала добавьте абонента." << endl;
                break;
            }
            for (int i = 0; i < subs.size(); i++) subs[i].print();

            int id;
            cout << "Введите ID абонента: ";
            cin >> id;
            cin.ignore(1000, '\n');
            int idx = findSubscriber(subs, id);
            if (idx == -1) {
                cout << "Абонент не найден." << endl;
                break;
            }

            string num, date;
            int mins;
            cout << "Дата (например 17.12.2026): ";
            getline(cin, date);
            cout << "Номер назначения: ";
            getline(cin, num);
            cout << "Длительность (мин.): ";
            cin >> mins;

            double cost = mins * 0.30;
            Account acc(nextAccId++, date);
            acc.addCall(CallRecord(nextCallId++, date, mins, cost, num));
            acc.calcServices(subs[idx].services);
            subs[idx].accounts.push_back(acc);

            cout << "Счет создан:" << endl;
            acc.print();
            break;
        }
        case 5: {
            if (subs.empty()) {
                cout << "Сначала добавьте абонента." << endl;
                break;
            }
            for (int i = 0; i < subs.size(); i++) subs[i].print();

            int id;
            cout << "Введите ID абонента: ";
            cin >> id;
            int idx = findSubscriber(subs, id);
            if (idx == -1) {
                cout << "Абонент не найден." << endl;
                break;
            }

            bool hasUnpaid = false;
            for (int i = 0; i < subs[idx].accounts.size(); i++) {
                if (subs[idx].accounts[i].status == Unpaid) {
                    subs[idx].accounts[i].print();
                    hasUnpaid = true;
                }
            }
            if (!hasUnpaid) {
                cout << "Неоплаченных счетов нет." << endl;
                break;
            }

            int accId;
            cout << "Введите номер счета: ";
            cin >> accId;
            cin.ignore(1000, '\n');

            bool paid = false;
            for (int i = 0; i < subs[idx].accounts.size(); i++) {
                if (subs[idx].accounts[i].id == accId && subs[idx].accounts[i].status == Unpaid) {
                    string method;
                    cout << "Способ оплаты (карта/наличные): ";
                    getline(cin, method);
                    Payment p(nextPayId++, "17.12.2026", subs[idx].accounts[i].getTotal(), method);
                    if (p.process(subs[idx].accounts[i])) {
                        cout << "Счет оплачен!" << endl;
                    } else {
                        cout << "Ошибка оплаты." << endl;
                    }
                    paid = true;
                    break;
                }
            }
            if (!paid) cout << "Счет не найден." << endl;
            break;
        }
        case 6: {
            admin.showUnpaidAccounts(subs);
            break;
        }
        case 7: {
            if (subs.empty()) {
                cout << "Список пуст." << endl;
                break;
            }
            for (int i = 0; i < subs.size(); i++) subs[i].print();

            int id;
            cout << "Введите ID абонента для блокировки: ";
            cin >> id;
            int idx = findSubscriber(subs, id);
            if (idx == -1) {
                cout << "Абонент не найден." << endl;
            } else {
                admin.blockSubscriber(subs[idx]);
                cout << "Абонент заблокирован." << endl;
            }
            break;
        }
        case 8:
            cout << "Выход из программы." << endl;
            break;
        default:
            cout << "Неверный пункт меню." << endl;
            break;
        }
    }

    return 0;
}
