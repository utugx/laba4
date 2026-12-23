#ifndef SORTVISUALIZER_H
#define SORTVISUALIZER_H

class QPainter;

// узел односвязного списка: значение + указатель на следующий
struct Node {
    int   value;
    Node* next;
};

// фазы визуализации одного шага:
// PhaseMove   — индексы только что переместились, показываем новое положение
// PhaseBlink  — сравниваемые элементы мигают красным
// PhaseAction — выполняем сравнение и при необходимости обмен
enum VisPhase {
    PhaseMove,
    PhaseBlink,
    PhaseAction
};

// полное состояние визуализатора: список, параметры генерации,
// текущие индексы алгоритма, подсветка, счётчики и управление таймером
struct State {
    Node* head;        // голова односвязного списка
    int   size;        // количество элементов
    int   maxValue;    // максимум, для масштабирования столбиков

    int   algo;        // 0 — Bubble, 1 — Insertion

    int   genMin;      // минимальное значение генерации
    int   genMax;      // максимальное значение генерации
    int   arrayType;   // тип массива: случайный, обратный и т.д.

    int   pass;        // номер прохода внешнего цикла
    Node* iNode;       // внешний индекс (зелёный)
    Node* jNode;       // внутренний индекс (жёлтый)
    Node* minNode;     // задел под selection, сейчас не используется
    int   carry;
    bool  innerStarted; // внутренний цикл уже начат

    Node* comparing1;  // первый сравниваемый узел
    Node* comparing2;  // второй сравниваемый узел

    VisPhase phase;    // текущая фаза визуализации
    int      blinkLeft; // сколько тиков мигания осталось

    int   comparisons; // счётчик сравнений
    int   swaps;       // счётчик обменов

    bool  running;     // таймер запущен
    bool  finished;    // сортировка завершена
    int   speedMs;     // интервал таймера в миллисекундах
};

// глобальное состояние визуализатора
extern State g;

// создаёт новый узел списка со значением value
Node* createNode(int value);

// очищает односвязный список и освобождает память.
// двойной указатель нужен, чтобы обнулить head в вызывающей функции
void clearList(Node** head);

// строит список из массива mas размера size.
// старый список предварительно очищается
void buildListFromArray(Node** head, int *mas, int size);

// возвращает максимальное значение в списке
int findMax(Node* head);

// выделяет память и заполняет массив размера size числами в диапазоне [minVal, maxVal].
// type: 0 — случайный, 1 — обратный порядок, 2 — почти отсортированный, иначе — мало уникальных
int* createArray(int size, int minVal, int maxVal, int type);

// генерирует новые данные, строит список и обновляет size/maxValue в состоянии g
void generateNewData(int size);

// сбрасывает состояние алгоритма: индексы, фазы, счётчики, флаги запуска
void resetAlgorithmState();

// запускает фазу мигания для двух сравниваемых узлов
void startBlink(Node* a, Node* b);

// один шаг пузырьковой сортировки с учётом текущей фазы визуализации.
// возвращает true, когда сортировка завершена
bool stepBubble();

// один шаг сортировки вставками с учётом текущей фазы визуализации.
// возвращает true, когда сортировка завершена
bool stepInsertion();

// рисует столбики значений на виджете и легенду
void drawBars(QPainter &p, int w, int h);

#endif 