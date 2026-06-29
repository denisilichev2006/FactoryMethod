#include <iostream>
#include <string>

class Transport {
public:
    virtual ~Transport() {}
    virtual std::string Deliver() const = 0;
};

class Truck : public Transport {
public:
    std::string Deliver() const override {
        return "Доставка грузовиком по дороге";
    }
};

class Ship : public Transport {
public:
    std::string Deliver() const override {
        return "Доставка кораблём по морю";
    }
};


class Logistics {
public:
    virtual ~Logistics() {}
    virtual Transport* CreateTransport() const = 0;

    void PlanDelivery() const {
        Transport* t = CreateTransport();
        std::cout << "Логистика: " << t->Deliver() << "\n";
        delete t;
    }
};

class RoadLogistics : public Logistics {
public:
    Transport* CreateTransport() const override {
        return new Truck();
    }
};

class SeaLogistics : public Logistics {
public:
    Transport* CreateTransport() const override {
        return new Ship();
    }
};

void ClientCode(const Logistics& logistics) {
    logistics.PlanDelivery();
}

int main() {
    Logistics* logistics;

    std::cout << "=== Наземная логистика ===\n";
    logistics = new RoadLogistics();
    ClientCode(*logistics);
    delete logistics;

    std::cout << "\n=== Морская логистика ===\n";
    logistics = new SeaLogistics();
    ClientCode(*logistics);
    delete logistics;

    return 0;
}