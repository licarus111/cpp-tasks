///Ресурс
///офисная техника (принтер, сканер).
///Что добавил
///метод Rename(): принимает новое имя, меняет старое имя на новое и выводит строку вида "старое имя: ... - новое имя: ..."
///Как проверяем корректность RAII:
///вводим внешний флаг busy, меняем его на
///true каждый раз, когда ресурс начинает использоваться (в конструкторе), и
///false каждый раз, когда ресурс прекращает использоваться (в деструкторе).
///Вывод free означает, что в обоих сценариях все ресурсы закрыты.

#include <iostream>
#include <string>
#include <exception>

class LabLock {
public:
  LabLock(const std::string& name, bool& busy) : name_(name), acquired_(true), is_busy_(busy) {
    is_busy_ = true;
    std::cout << "acquired " << name_ << '\n';
  }

  LabLock(const LabLock&) = delete;
  LabLock& operator=(const LabLock&) = delete;

  ~LabLock() {
    if (acquired_) {
      acquired_ = false;
      is_busy_ = false;
      std::cout << "released " << name_ << '\n';
    }
  }

  void Use() const {
    if (acquired_) {
      std::cout << "using " << name_ << '\n';
    }
  }

  void Rename(const std::string& s) {
    std::cout << "old name: " << name_ << " - ";
    name_ = s;
    std::cout << "new name: " << name_ << '\n';
  }

private:
  bool acquired_{false};
  std::string name_;
  bool& is_busy_;
};


int main() {
  bool busy = false;

  {
    LabLock lock("Printer", busy);
    lock.Rename("Bob's Printer");
    lock.Use();
  }

  std::cout << (busy ? "busy" : "free") << "\n\n";

  try {
    LabLock lock("Scanner", busy);
    lock.Use();
    throw std::exception();
  } catch (const std::exception& e) {
    std::cout << "error: " << e.what() << '\n';
  }
  std::cout << (busy ? "busy" : "free") << '\n';
}

