// BDN

#include <iostream>

// Множество символов (коды ASCII) в виде вектора индикаторов
// Основан на битовых операциях
class CharSet 
{
private:
    const size_t BYTE_COUNT  = 32;  // 32 байта = 256 бит
    size_t _size = 0;               // Размер множества
    unsigned char* _data = nullptr; // Указатель на чарики
    
    // просто лень каждый раз считать, по этому сделаем хелперов
    // индекс байта
    size_t getByteIndex(unsigned char c) const 
    {
        return c / 8;
    }
    // индекс бита
    size_t getBitIndex(unsigned char c) const
    {
        return c % 8;
    }
    // готовая маска (элемент на iм месте)
    unsigned char getMask(unsigned char c) const
    {
        return 1 << getBitIndex(c);
    }
    // Считаем размер, путем подсчета единичек. Можно использовать std::popcount из <bit>, если C++20
    // Он подбирает функции компилятора (__builtin_popcount в GCC/Clang или __popcnt в MSVC), 
    // можно как-то постараться вытаскивать из окружения тип компилятора и подставлять, но я не придумал (может потом)
    // А так еще можно посчитать по методу Брайана Кернигана
    size_t getSizeChar(unsigned char c)
    {
        size_t size = 0;
        while (c)
        {
            c &= (c - 1);   // Обнуляет самый правый бит, который 1
            size++;
        }
        return size;
    }
//     #include <bit> 
//     size_t getSizeChar(unsigned char c) 
//     {
//         size_t size = 0;
//         size += std::popcount(c); 
//     }

    


public:
    // Конструктор
    CharSet()
    {
        _data = new unsigned char[BYTE_COUNT](); // () в конце позволяют сразу создать массив с нулями
    }

    // Конструктор копирования
    CharSet (const CharSet& other)
    {
        this->_size = other._size;
        this->_data = new unsigned char[BYTE_COUNT]; // тут уже не важны везде 0, так как скопируем уже готовые моменты
        for (int i = 0; i < BYTE_COUNT; i++)
        {
            this->_data[i] = other._data[i];
        }
    }

    // Оператор присваивания копированием
    CharSet& operator=(const CharSet& other)
    {
        // проверка на самоприсваивание (a=a)
        if (this == &other) {
            return *this;
        }
        this->_size = other._size;
        for (int i = 0; i < BYTE_COUNT; i++)
        {
            this->_data[i] = other._data[i];
        }
        return *this;
    }

    // Конструктор перемещения
    CharSet (CharSet&& other) noexcept
    {
        this->_size = other._size;
        this->_data = other._data;
        other._data = nullptr;
        other._size = 0;

    }

    // Оператор присваивания перемещением
    CharSet& operator=(CharSet&& other) noexcept
    {
        // проверка на самоприсваивание (a=a)
        if (this == &other) {
            return *this;
        }
        delete[] this->_data;
        this->_size = other._size;
        this->_data = other._data;
        other._data = nullptr;
        other._size = 0;
        return *this;
    }

    // Проверка есть ли символ
    bool isContain(unsigned char c) const
    {
        // Проверяем есть ли в этом месте 1, например:
        // 11011000 - _data[index], 00100000 - маска символа => 00000000 != 00100000 => false => такого нет
        // 11011000 и 10000000 => 10000000 == 10000000 => true => такой есть
        unsigned char mask = getMask(c);
        return (_data[getByteIndex(c)] & mask) == mask; 
    }

    // Добавление
    void insert(unsigned char c)
    {
        if (!isContain(c))
        {
            _data[getByteIndex(c)] |= getMask(c);
            _size++;
        }
    }

    // Удаление
    void erase(unsigned char c)
    {
        if (isContain(c))
        {
            _data[getByteIndex(c)] &= ~getMask(c);
            _size--;
        }
    }

    // Объединнение множеств
    CharSet operator+ (const CharSet& other)
    {
        CharSet res;
        size_t newSize = 0;
        for (int i = 0; i < BYTE_COUNT; i++)
        {
            res._data[i] = this->_data[i] | other._data[i];
            newSize += getSizeChar(res._data[i]);
        }
        
        res._size = newSize;
        return res;
    }

    // Пересечение множеств
    CharSet operator* (const CharSet& other)
    {
        CharSet res;
        size_t newSize = 0;
        for (int i = 0; i < BYTE_COUNT; i++)
        {
            res._data[i] = this->_data[i] & other._data[i];
            newSize += getSizeChar(res._data[i]);
        }
        
        res._size = newSize;
        return res;
    }

    // Разность множеств
    CharSet operator- (const CharSet& other)
    {
        CharSet res;
        size_t newSize = 0;
        for (int i = 0; i < BYTE_COUNT; i++)
        {
            res._data[i] = this->_data[i] & ~other._data[i];
            newSize += getSizeChar(res._data[i]);
        }
        
        res._size = newSize;
        return res;
    }

    // Вывод. Примерно так будет {A, B, C}
    friend std::ostream& operator<< (std::ostream& os, const CharSet& set)
    {
        os << '{';              // Просто красиво вывести множество внутри {}
        bool isFirst = true;    // Чтобы не ставить запятую пере первым элементом

        for (int i = 0; i < 256; i++)
        {
            if (set.isContain(i))
            {
                if (!isFirst) os << ", ";
                os << (char)i;
                isFirst = false;
            }
        }

        os << '}';
        return os;
    }

    // Просто вывод размера для проверки
    size_t getSize() const 
    {
        return _size;
    }

    // Деструктор
    ~CharSet()
    {
        delete[] _data;
        _data = nullptr;
    }

};

