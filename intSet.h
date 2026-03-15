// BDN

#include <iostream>
#include <algorithm> // for min, max

// Множество целочисленных типов заданного диапазона [l, r] в виде вектора индикаторов
// Основан на битовых операциях
class IntSet 
{
private:
    int _l;                         // Левая граница диапазона
    int _r;                         // Правая граница диапазона
    size_t _byteCount;              // Сколько байтов потребовалось выделить
    size_t _size = 0;               // Размер множества
    unsigned char* _data = nullptr; // Динамический массив бит

    // Аналогичные хелперы
    bool isValid (int k) const
    {
        return _l <= k && k <= _r;
    }
    size_t getByteIndex (int k) const
    {
        return (k -_l) / 8;
    }
    size_t getBiteIndex (int k) const
    {
        return (k - _l) % 8;
    }
    unsigned char getMask (int k) const
    {
        return 1 << getBiteIndex(k);
    }

public:
    // Конструкто
    IntSet(int l, int r)
    {
        // ПРоверяем диапазон и делаем его коректным, если вдруг
        if (l > r) std::swap(l, r);
  
        _l = l;
        _r = r;
        _byteCount = (r - l) / 8 + 1;
        
        _data = new unsigned char[_byteCount]();
    }

    // Объединение
    IntSet operator+ (const IntSet& other) const
    {
        int newL = std::min(this->_l, other._l);
        int newR = std::max(this->_r, other._r);
        IntSet res(newL, newR);
        for (int i = newL; i <= newR; i++)
        {
            if (this->isContain(i)) res.insert(i);
            if (other.isContain(i)) res.insert(i);
        }

        return res;
    }

    // пересечение
    IntSet operator* (const IntSet& other) const
    {
        int newL = std::max(this->_l, other._l);
        int newR = std::min(this->_r, other._r);
        IntSet res(newL, newR);
        for (int i = newL; i <= newR; i++)
        {
            if (this->isContain(i) && other.isContain(i)) res.insert(i);
        }

        return res;
    }

    // вычитание
    IntSet operator- (const IntSet& other) const
    {
        int newL = this->_l;
        int newR = this->_r;
        IntSet res(newL, newR);
        for (int i = newL; i <= newR; i++)
        {
            if (this->isContain(i) && !other.isContain(i)) res.insert(i);
        }

        return res;
    }

    // Вывод
    friend std::ostream& operator<< (std::ostream& os, const IntSet& set)
    {
        os << '{';
        bool isFirst = true;

        for (int i = set._l; i <= set._r; i++)
        {
            if (set.isContain(i))
            {
                if (!isFirst) os << ", ";
                os << i;
                isFirst = false;
            }
        }

        os << '}';
        return os;
    }

    // Прсто скопированы из чариков и чуть корректированы

    // Конструктор копирования
    IntSet (const IntSet& other)
    {
        this->_r = other._r;
        this->_l = other._l;
        this->_size = other._size;
        this->_byteCount = other._byteCount;
        this->_data = new unsigned char[other._byteCount];
        for (int i = 0; i < this->_byteCount; i++)
        {
            this->_data[i] = other._data[i];
        }
    }

    // Конструктор перемещения
    IntSet (IntSet&& other) noexcept
    {
        this->_r = other._r;
        this->_l = other._l;
        this->_size = other._size;
        this->_byteCount = other._byteCount;
        this->_data = other._data;
        other._data = nullptr;
        other._size = 0;
        other._byteCount = 0;
    }

    // Оператор присваивания перемещением
    IntSet& operator=(IntSet&& other) noexcept
    {
        // проверка на самоприсваивание (a=a)
        if (this == &other) {
            return *this;
        }
        delete[] this->_data;
        this->_r = other._r;
        this->_l = other._l;
        this->_size = other._size;
        this->_byteCount = other._byteCount;
        this->_data = other._data;
        other._data = nullptr;
        other._size = 0;
        other._byteCount = 0;
    }

    // Оператор присваивания копированием
    IntSet& operator=(const IntSet& other)
    {
        // проверка на самоприсваивание (a=a)
        if (this == &other) {
            return *this;
        }
        this->_r = other._r;
        this->_l = other._l;
        this->_size = other._size;
        this->_byteCount = other._byteCount;
        for (int i = 0; i < this->_byteCount; i++)
        {
            this->_data[i] = other._data[i];
        }
        return *this;
    }

    // Проверка есть ли символ
    bool isContain(int k) const
    {
        if (!isValid(k)) return false;
        // Проверяем есть ли в этом месте 1, например:
        // 11011000 - _data[index], 00100000 - маска символа => 00000000 != 00100000 => false => такого нет
        // 11011000 и 10000000 => 10000000 == 10000000 => true => такой есть
        unsigned char mask = getMask(k);
        return (_data[getByteIndex(k)] & mask) == mask; 
    }

    // Без проверки, тк внутри isContain уже она есть
    // Добавление
    void insert(int k)
    {
        if (!isContain(k))
        {
            _data[getByteIndex(k)] |= getMask(k);
            _size++;
        }
    }

    // Удаление
    void erase(int k)
    {
        if (isContain(k))
        {
            _data[getByteIndex(k)] &= ~getMask(k);
            _size--;
        }
    }

    // Деструктор 
    ~IntSet()
    {
        delete[] _data;
        _data = nullptr;
    }
};
