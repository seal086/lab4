/*
 * Визуализация сортировок — Qt 5.15
 * Односвязный список
 *
 * Наглядный сценарий:
 *   1. Индексы двигаются (зелёный = i, жёлтый = j)
 *   2. После перемещения — мигание (красные)
 *   3. Затем сравнение / обмен
 *   4. Индекс продолжает движение
 */

#include <QApplication>
#include <QWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QSpinBox>
#include <QSlider>
#include <QPainter>
#include <QPaintEvent>
#include <QRandomGenerator>
#include <algorithm>
#include <vector>
#include "list.h"

// ============================================================
struct Node {
    int   value;
    Node* next;
};

// Фазы визуализации одного шага
enum VisPhase {
    PhaseMove,      // индекс(ы) только что переместились
    PhaseBlink,     // мигаем сравниваемые элементы
    PhaseAction     // выполняем сравнение / обмен
};

// ============================================================

//Структура которя описывает текущее состояние шага. Посмотрите на параметры. Можно модифицировать
struct State {
    Node* head;
    int   size;
    int   maxValue;

    int   algo;                 // 0 Bubble, 1 Your Method

    //Характеристики генерации
    int   genMin;
    int   genMax;
    int   arrayType;

    // Индексы алгоритма
    int   pass;
    Node* iNode;                // внешний индекс  → ЗЕЛЁНЫЙ
    Node* jNode;                // внутренний индекс → ЖЁЛТЫЙ
    Node* minNode;              // для Selection / current_node в Insertion
    int   key;
    bool  innerStarted;

    // Новые поля для InsertionSort
    bool  insertFound;          // аналог find
    int   insertLastVal;        // аналог last_value

    // Подсветка сравнения
    Node* comparing1;
    Node* comparing2;

    // Управление фазами
    VisPhase phase;
    int      blinkLeft;         // сколько тиков мигания осталось

    //сравнения и свапы
    int   comparisons;
    int   swaps;

    //статус
    bool  running;
    bool  finished;

    //скорость
    int   speedMs;
};


//Состояние объявляем глобальным
State g;

// ============================================================
//                     Для списка
// ============================================================

//создаёт нод и возвращает его адрес
Node* createNode(int value)
{
    Node* n = new Node;
    n->value = value;
    n->next  = nullptr;
    return n;
}

//добавление элемента со значением value в конец списка с головным элементом head
void pushback(struct Node **head, int value) {
    struct Node *new_node = (Node*)malloc(sizeof(struct Node));

    printf("Current value to add to back of list - %d\n", value);
    if (new_node != NULL) {
        new_node->value = value;
        new_node->next = NULL;
        if (*head == NULL) {
            *head = new_node;
        } else {
            struct Node *current = *head;
            while (current->next != NULL) {
                current = current->next;

            }
            current->next = new_node;
        }
    }
}

// Подумайте, почему тут двойной указатель. Напришите ответ в комментариях кода
void clearList(Node** head)
{
    //чтобы полностью удалить список, нужен адрес и самого головного элемента, чтобы от списка ничего не осталось
    //Реализовать самостоятельно
    if (*head != NULL) {
        struct Node *current_node = *head;
        while (current_node) {
            //printf("%d, ", current_node->value);
            struct Node *next_node = current_node->next;
            free(current_node);
            current_node = next_node;
        }
        *head = NULL;
    }
}

//Создание списка из массива
void buildListFromArray(Node** head, int *mas, int size)
{
    for (int i=0; i<size; i++) {
        pushback(head, mas[i]);
    }

}


int findMax(Node* head)
{
    if (!head) return 1;
    int m = head->value;
    for (Node* p = head->next; p; p = p->next)
        if (p->value > m) m = p->value;
    return m;
}

// ============================================================
//                     Генерация данных. Тут используем вашу функцию по генерации данных
// ============================================================

int* CreateArrayOfTypeWithRange(size_t size, int RangeA, int RangeB, int type) {
    int *mas = (int*)calloc(size, sizeof(int));
    if (type == 0) {
        for (int i=0; i<size; i++) {
            mas[i] = RangeA + rand()%abs(RangeB-RangeA+1);
            printf("%d, ", mas[i]);
        }
    } else {
        if (type == 1 || type == 2) {
            int start_pos = RangeA;
            int sign = 1;
            int step = 0;
            if (type == 1) {
                sign = -1;
                start_pos = RangeB;
            }
            for (int i=0; i<size; i++) {
                //преобразование в инт необходимо во избежание генерации мусорных значений
                if (type == 2 && step == rand()%5) {
                    mas[i] = start_pos+rand()%(RangeB-RangeA);
                } else {
                    mas[i] = start_pos+sign*i*(RangeB-RangeA)/(int)(size-1);
                }

                printf("%d, ", mas[i]);
            }
        } else {
            int unique_amount = 3+(rand()%5);
            int *unique_mas = (int*)malloc(sizeof(int)*unique_amount);
            for (int i=0; i<unique_amount; i++) {
                unique_mas[i] = RangeA+rand()%(RangeB-RangeA);
            }
            for (int i=0; i<size; i++) {
                mas[i] = unique_mas[rand()%unique_amount];
            }

        }
    }
    return mas;
}



//!!!!Нужно сгенерировать данные , что бы увидеть результат!!!
void generateNewData()
{
    clearList(&g.head);
    //Тут задается общее количество переменных. и генерируются данные
    const int SIZE = 16;
    int *arr = CreateArrayOfTypeWithRange(SIZE, g.genMin, g.genMax, g.arrayType);
    buildListFromArray(&g.head, arr, SIZE);
    free(arr);
    g.size     = SIZE;
    g.maxValue = findMax(g.head);
    if (g.maxValue < 1) g.maxValue = 1;
}

// ============================================================
//ресет алгоритма
void resetAlgorithmState()
{
    g.pass          = 0;
    g.iNode         = g.head;
    g.jNode         = nullptr;
    g.minNode       = nullptr;
    g.key           = 0;
    g.innerStarted  = false;

    // Сброс полей для InsertionSort
    g.insertFound   = false;
    g.insertLastVal = 0;

    g.comparing1    = nullptr;
    g.comparing2    = nullptr;

    g.phase        = PhaseMove;
    g.blinkLeft    = 0;

    g.comparisons  = 0;
    g.swaps        = 0;

    g.running      = false;
    g.finished     = false;
}

// ============================================================
//          ПОШАГОВЫЕ АЛГОРИТМЫ С ФАЗАМИ ВИЗУАЛИЗАЦИИ
//
//  Типичный цикл одного сравнения:
//    PhaseMove  → показали, куда переехали индексы (зелёный/жёлтый)
//    PhaseBlink → мигаем пару красным
//    PhaseAction→ делаем сравнение/обмен и готовим следующий ход
// ============================================================

//Начало мигания а и б, передача статуса в g
void startBlink(Node* a, Node* b)
{
    g.comparing1 = a;
    g.comparing2 = b;
    g.blinkLeft  = 5;          // количество переключений
    g.phase      = PhaseBlink;
}


// -------------------- Bubble --------------------
bool stepBubble()
{
    if (!g.head || g.size < 2) return true;

    // --- PhaseMove: двигаем j ---
    if (g.phase == PhaseMove) {
        if (!g.innerStarted) {
            g.jNode = g.head;
            g.innerStarted = true;
            // показали начальное положение j
            return false;
        }

        if (g.jNode && g.jNode->next) {
            // Готовимся сравнивать текущую пару → запускаем мигание
            startBlink(g.jNode, g.jNode->next);
            return false;
        }

        // Конец прохода
        g.pass++;
        g.innerStarted = false;
        g.jNode = nullptr;
        g.comparing1 = g.comparing2 = nullptr;

        if (g.pass >= g.size - 1)
            return true;

        g.phase = PhaseMove;
        return false;
    }

    // --- PhaseBlink обрабатывается в onTimer (просто мигаем) ---

    // --- PhaseAction: реальное сравнение ---
    if (g.phase == PhaseAction) {
        g.comparing1 = g.jNode;
        g.comparing2 = g.jNode->next;
        g.comparisons++;

        if (g.jNode->value > g.jNode->next->value) {
            std::swap(g.jNode->value, g.jNode->next->value);
            g.swaps++;
        }

        // Сдвигаем j дальше
        g.jNode = g.jNode->next;
        g.comparing1 = g.comparing2 = nullptr;
        g.phase = PhaseMove;       // следующий тик покажет новое положение j
        return false;
    }

    return false;
}

// -------------------- Ваша сортировка -----------------
bool someSort()
{


    return false;
}
// -------------------- Insertion --------------------
bool stepInsertion()
{
    if (!g.head || g.size < 2) return true;

    // 1. показ i и j
    if (g.phase == PhaseMove) {
        // первый запуск - iNode на начало списка
        if (!g.innerStarted) {
            g.iNode = g.head;
            g.innerStarted = true;
            g.jNode = nullptr;
            return false; // отрисовка начальной позиции
        }

        // нужно ли вставлять элемент?
        if (g.jNode == nullptr) {
            // конец списка - конец сортировки
            // сравнение последнего отсортированного нода с текущим
            if (!g.iNode || !g.iNode->next) {
                return true;
            }

            g.minNode = g.iNode->next;
            startBlink(g.iNode, g.minNode); // мигание нодами перед сравнением
            return false;
        }
        // внутренний цикл ? идем до миннода
        else {
            if (g.jNode != g.minNode) {
                // не нашли место - мигаем
                if (!g.insertFound) {
                    startBlink(g.jNode, g.minNode);
                } else {
                    // двигаем вправо при нахождении
                    g.phase = PhaseAction;
                }
                return false;
            } else {
                // дошли до миннода в внутр. цикле - конец
                g.phase = PhaseAction;
                return false;
            }
        }
    }

    // 2. действие(после красного)
    if (g.phase == PhaseAction) {
        g.comparing1 = g.comparing2 = nullptr; // убираем красный цвет

        // A: мы проверяли пару (last_node и current_node)
        if (g.jNode == nullptr) {
            g.comparisons++;
            if (g.minNode->value < g.iNode->value) {
                // порядок нарушен - запуск цикла
                g.insertFound = false;
                g.insertLastVal = 0;
                g.key = g.minNode->value; // value_to_insert
                g.jNode = g.head;         // current_place = *head
                g.phase = PhaseMove;      // желтый жинод на след. тике
            } else {
                // порядок нормальный - двигаем границу
                g.iNode = g.iNode->next;
                g.phase = PhaseMove;
            }
            return false;
        }

        // B: мы внутри внутреннего цикла (проход current_place)
        if (g.jNode != g.minNode) {
            //нашли ли мы место?
            if (!g.insertFound) {
                //уведичиваем кол-во сравнений
                g.comparisons++;
                //если жинод больше миннода, то кандидат для вставки - число жинода, а число в жиноде - число миннода
                //значит, мы нашли место(inserfound = true) и увелич-ем кол-во свапов
                if (g.jNode->value > g.key) {
                    g.insertLastVal = g.jNode->value;
                    g.jNode->value = g.key;
                    g.insertFound = true;
                    g.swaps++;
                }
            } else {
                // если нашли, сдвигаем элементы вправо
                int current_value = g.jNode->value;
                g.jNode->value = g.insertLastVal;
                g.insertLastVal = current_value;
                g.swaps++;
            }
            // обновляем жиноду
            g.jNode = g.jNode->next;
            g.phase = PhaseMove;
            return false;
        }
        // C: current_place дошёл до current_node (завершение внутреннего while)
        else {
            g.minNode->value = g.insertLastVal; // current_node->value = last_value;
            g.swaps++;

            // сброс внутр цикла и ++ iNode
            g.jNode = nullptr;
            g.minNode = nullptr;
            g.iNode = g.iNode->next;
            g.phase = PhaseMove;
            return false;
        }
    }

    return false;
}

// ============================================================
//                   Рисуем bars. Эту функцию смотрим внимательно
// ============================================================

void drawBars(QPainter &p, int w, int h)
{
    //заполнение прямоугольника цветом
    p.fillRect(0, 0, w, h, QColor(24, 24, 30));

    //если нет головы или размер = 0, продолжать нельзя
    if (!g.head || g.size == 0) return;

    //промежуток, ширина столбика
    int gap = 3;
    int barW = (w - 24) / g.size - gap;
    if (barW < 6) barW = 6;
    //максимальная высота
    int maxH = h - 52;
    int x = 12;


    bool blinkOn = (g.blinkLeft % 2 == 1);

    //проходимся по списку с головы до тех пор, пока сущ-ет текущий эл-т
    for (Node* node = g.head; node; node = node->next) {
        //высота столбика
        int barH = (node->value * maxH) / g.maxValue;
        if (barH < 4) barH = 4;
        int y = h - barH - 32;

        QColor color(55, 140, 210);   // обычный

        // Жёлтый — внутренний индекс j
        if (node == g.jNode)
            color = QColor(240, 190, 40);

        // Зелёный — внешний индекс i (приоритет выше)
        if (node == g.iNode)
            color = QColor(45, 185, 85);

        // Красный — сравнение / мигание (самый высокий приоритет)
        if (node == g.comparing1 || node == g.comparing2) {
            if (g.phase == PhaseBlink && g.blinkLeft > 0)
                color = blinkOn ? QColor(255, 65, 65) : QColor(90, 30, 30);
            else
                color = QColor(230, 60, 60);
        }

        //рисуем скруглённый прямоугольник
        p.setBrush(color);
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(x, y, barW, barH, 4, 4);

        // значение
        p.setPen(QColor(220, 220, 220));
        p.setFont(QFont("Segoe UI", 9));
        p.drawText(x - 1, h - 24, barW + 2, 18,
                   Qt::AlignHCenter | Qt::AlignTop,
                   QString::number(node->value));

        x += barW + gap;
    }

    // Легенда
    p.setPen(QColor(160, 160, 160));
    p.setFont(QFont("Segoe UI", 10));
    p.drawText(12, 18, "Зелёный = i (внешний)    Жёлтый = j (внутренний)    Красный + мигание = сравнение");
}

// ============================================================
//                    Здесь виджеты. Нужны нам для организации визуального интерфейса. Это Классы.
// ============================================================

class Canvas : public QWidget
{
    Q_OBJECT
public:
    explicit Canvas(QWidget *parent = nullptr) : QWidget(parent) {
        setMinimumHeight(330);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }
protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        drawBars(p, width(), height());
    }
};

class MainWindow : public QWidget
{
    Q_OBJECT
public:
    //Создаем окно
    MainWindow(QWidget *parent = nullptr) : QWidget(parent)
    {
        setWindowTitle("Визуализация сортировок — наглядные индексы (Qt 5.15)");
        resize(960, 660);


        comboAlgo = new QComboBox;
        comboAlgo->addItem("Bubble Sort");
        comboAlgo->addItem("Insertion Sort");



        comboType = new QComboBox;
        comboType->addItem("Случайный");
        comboType->addItem("Обратный порядок");
        comboType->addItem("Почти отсортированный");
        comboType->addItem("Мало уникальных");

        //инт
        spinMin = new QSpinBox;
        spinMin->setRange(1, 999);
        spinMin->setValue(5);
        spinMin->setPrefix("от ");

        spinMax = new QSpinBox;
        spinMax->setRange(1, 999);
        spinMax->setValue(99);
        spinMax->setPrefix("до ");

        btnGenerate = new QPushButton("Сгенерировать");

        //ползунок
        sliderSpeed = new QSlider(Qt::Horizontal);
        sliderSpeed->setRange(50, 800);
        sliderSpeed->setValue(220);
        sliderSpeed->setMinimumWidth(150);
        lblSpeed = new QLabel("220 мс");

        btnStart = new QPushButton("Старт");
        btnPause = new QPushButton("Пауза");
        btnReset = new QPushButton("Сброс");

        statsLabel = new QLabel;
        statsLabel->setStyleSheet("font-size: 14px; color: #e0e0e0; padding: 4px;");

        canvas = new Canvas;

        QHBoxLayout *row1 = new QHBoxLayout;
        row1->addWidget(new QLabel("Алгоритм:"));
        row1->addWidget(comboAlgo);
        row1->addSpacing(12);
        row1->addWidget(new QLabel("Тип:"));
        row1->addWidget(comboType);
        row1->addSpacing(8);
        row1->addWidget(spinMin);
        row1->addWidget(spinMax);
        row1->addWidget(btnGenerate);
        row1->addStretch();

        QHBoxLayout *row2 = new QHBoxLayout;
        row2->addWidget(new QLabel("Скорость:"));
        row2->addWidget(sliderSpeed);
        row2->addWidget(lblSpeed);
        row2->addSpacing(20);
        row2->addWidget(btnStart);
        row2->addWidget(btnPause);
        row2->addWidget(btnReset);
        row2->addStretch();

        QVBoxLayout *mainLay = new QVBoxLayout(this);
        mainLay->addLayout(row1);
        mainLay->addLayout(row2);
        mainLay->addWidget(statsLabel);
        mainLay->addWidget(canvas, 1);

        timer = new QTimer(this);

        //коннект события с функцией
        connect(timer, &QTimer::timeout, this, &MainWindow::onTimer);

        connect(btnStart,    &QPushButton::clicked, this, &MainWindow::onStart);
        connect(btnPause,    &QPushButton::clicked, this, &MainWindow::onPause);
        connect(btnReset,    &QPushButton::clicked, this, &MainWindow::onReset);
        connect(btnGenerate, &QPushButton::clicked, this, &MainWindow::onGenerate);
        connect(comboAlgo,   QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &MainWindow::onAlgoChanged);
        connect(sliderSpeed, &QSlider::valueChanged, this, &MainWindow::onSpeedChanged);

        //"врождённые" значения
        g.head = nullptr;
        g.genMin = 5;
        g.genMax = 99;
        g.arrayType = 0;
        g.speedMs = 220;
        g.algo = 0;

        //случаная генерация
        generateNewData();
        //обнуляем состояние алгоритма и обновляем визуал
        resetAlgorithmState();
        updateStats();
        canvas->update();
    }

    ~MainWindow() { clearList(&(g.head)); }

private slots:
    void onTimer()
    {
        if (!g.running || g.finished) return;

        // ----- Фаза мигания -----
        if (g.phase == PhaseBlink) {
            if (g.blinkLeft > 0) {
                g.blinkLeft--;
                canvas->update();
                return;
            }
            // Мигание закончилось → переходим к действию
            g.phase = PhaseAction;
            // сразу выполняем действие в этом же тике
        }

        // ----- Движение индексов или действие -----
        bool done = false;

        // Разберитесь, как работает оператор switch!!!!!!!
        // свитч выполняет особые действия для каждого из кейсов, как если бы мы написали
        //if (case==0) done = stepBubble(); только проще для чтения
        switch (g.algo) {
            case 0: done = stepBubble();     break;
            case 1: done = stepInsertion();
        }

        //обновляем интерфейс
        updateStats();
        canvas->update();

        //если закончили, в состояние указываем соответствующие параметры
        if (done) {
            g.finished = true;
            g.running  = false;
            timer->stop();
            btnStart->setText("Старт");
            statsLabel->setText(statsLabel->text() + "   Готово");
        }
    }

    void onStart()
    {
        if (g.finished) {
            resetAlgorithmState();
            canvas->update();
        }
        g.running  = true;
        g.finished = false;
        timer->start(g.speedMs);
        btnStart->setText("Идёт...");
    }

    void onPause()
    {
        if (!g.running) return;
        g.running = false;
        timer->stop();
        btnStart->setText("Старт");
    }

    void onReset()
    {
        timer->stop();
        generateNewData();
        resetAlgorithmState();
        updateStats();
        canvas->update();
        btnStart->setText("Старт");
    }

    void onGenerate()
    {
        timer->stop();
        g.genMin    = spinMin->value();
        g.genMax    = spinMax->value();
        g.arrayType = comboType->currentIndex();
        generateNewData();
        resetAlgorithmState();
        updateStats();
        canvas->update();
        btnStart->setText("Старт");
    }

    void onAlgoChanged(int index)
    {
        g.algo = index;
        onReset();
    }

    void onSpeedChanged(int value)
    {
        g.speedMs = value;
        lblSpeed->setText(QString("%1 мс").arg(value));
        if (g.running)
            timer->setInterval(value);
    }

private:
    //Обновление статуса
    void updateStats()
    {
        // что здесь объявляем???? типы сортировок
        const char* names[] = {"Bubble", "Insertion"};

        statsLabel->setText(
            QString("[%1]   Сравнений: %2    Обменов: %3    Элементов: %4")
                .arg(names[g.algo])
                .arg(g.comparisons)
                .arg(g.swaps)
                .arg(g.size));
    }

    //Объявляем указатели на виджеты
    QComboBox   *comboAlgo;
    QComboBox   *comboType;
    QSpinBox    *spinMin;
    QSpinBox    *spinMax;
    QPushButton *btnGenerate;
    QSlider     *sliderSpeed;
    QLabel      *lblSpeed;
    QPushButton *btnStart;
    QPushButton *btnPause;
    QPushButton *btnReset;
    QLabel      *statsLabel;
    Canvas      *canvas;
    QTimer      *timer;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");

    MainWindow w;
    w.show();

    return app.exec();
}

#include "main.moc"
