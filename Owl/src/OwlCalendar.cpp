//-----------------------------------------------------------------------------------
// Program   : OwlCalendar.cpp
//
// Doel      : Implementation for OwlCalendar class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlWindow
#define Uses_OwlCalendar
#define Uses_OwlDisplay
#define Uses_OwlEvent
#define Uses_OwlKey
#define Uses_OwlColorPalette

#include <Owl.h>
#include <ctime>
#include <cstdio>
#include <algorithm>

using namespace owl;

namespace
{
    const char* monthNames[12] = {
        "Januari", "Februari", "Maart", "April", "Mei", "Juni",
        "Juli", "Augustus", "September", "Oktober", "November", "December"
    };
}

//-----------------------------------------------------------------------------------
OwlCalendar::OwlCalendar(int x, int y, int year, int month, int day)
    : OwlWindow(x, y, 9, 24, ""),
    currentYear(year),
    currentMonth(month),
    currentDay(day)
{
    setState(sfSelectable, true);

    setColor(cWindow);

    if (year <= 0 || month <= 0 || day <= 0)
    {
        setToday();
    } else
    {
        setDate(year, month, day);
    }
}

//-----------------------------------------------------------------------------------
OwlCalendar::~OwlCalendar()
{
}

//-----------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------
void OwlCalendar::setToday()
{
    std::time_t now = std::time(nullptr);
    std::tm lt{};
    bool ok = false;

#ifdef _WIN32
    ok = (localtime_s(&lt, &now) == 0);
#else
    ok = (localtime_r(&now, &lt) != nullptr);
#endif

    if (ok)
    {
        currentYear = lt.tm_year + 1900;
        currentMonth = lt.tm_mon + 1;
        currentDay = lt.tm_mday;
    } else
    {
        currentYear = 2026;
        currentMonth = 1;
        currentDay = 1;
    }
}

//-----------------------------------------------------------------------------------
void OwlCalendar::setDate(int year, int month, int day)
{
    currentYear = std::max(1, std::min(9999, year));
    currentMonth = std::max(1, std::min(12, month));
    int maxD = daysInMonth(currentYear, currentMonth);
    currentDay = std::max(1, std::min(maxD, day));
}

//-----------------------------------------------------------------------------------
OwlDate OwlCalendar::getDate() const
{
    OwlDate d;
    d.year = currentYear;
    d.month = currentMonth;
    d.day = currentDay;
    return d;
}

//-----------------------------------------------------------------------------------
void OwlCalendar::setOnSelect(std::function<void(const OwlDate&)> callback)
{
    onSelect = callback;
}

//-----------------------------------------------------------------------------------
void OwlCalendar::getRecord(void* rec)
{
    if (rec != nullptr)
    {
        *static_cast<OwlDate*>(rec) = getDate();
    }
}

//-----------------------------------------------------------------------------------
void OwlCalendar::setRecord(const void* rec)
{
    if (rec != nullptr)
    {
        const OwlDate* d = static_cast<const OwlDate*>(rec);
        setDate(d->year, d->month, d->day);
    }
}

//-----------------------------------------------------------------------------------
int OwlCalendar::daysInMonth(int year, int month) const
{
    static const int days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2)
    {
        bool leap = ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
        return leap ? 29 : 28;
    }
    return days[month - 1];
}

//-----------------------------------------------------------------------------------
int OwlCalendar::firstWeekdayOfMonth(int year, int month) const
{
    // Sakamoto's algoritme (0 = Zondag .. 6 = Zaterdag) -> omzetten naar 0 = Maandag .. 6 = Zondag
    static const int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
    int y = year;
    if (month < 3)
    {
        y -= 1;
    }
    int sundayBased = (y + y / 4 - y / 100 + y / 400 + t[month - 1] + 1) % 7;
    return (sundayBased + 6) % 7;
}

//-----------------------------------------------------------------------------------
void OwlCalendar::changeMonth(int delta)
{
    currentMonth += delta;
    while (currentMonth > 12)
    {
        currentMonth -= 12;
        currentYear++;
    }
    while (currentMonth < 1)
    {
        currentMonth += 12;
        currentYear--;
    }
    int maxD = daysInMonth(currentYear, currentMonth);
    if (currentDay > maxD)
    {
        currentDay = maxD;
    }
}

//-----------------------------------------------------------------------------------
void OwlCalendar::changeYear(int delta)
{
    currentYear = std::max(1, std::min(9999, currentYear + delta));
    int maxD = daysInMonth(currentYear, currentMonth);
    if (currentDay > maxD)
    {
        currentDay = maxD;
    }
}

//-----------------------------------------------------------------------------------
void OwlCalendar::moveDayBy(int deltaDays)
{
    int day = currentDay + deltaDays;
    while (day > daysInMonth(currentYear, currentMonth))
    {
        day -= daysInMonth(currentYear, currentMonth);
        changeMonth(1);
    }
    while (day < 1)
    {
        changeMonth(-1);
        day += daysInMonth(currentYear, currentMonth);
    }
    currentDay = day;
}

//-----------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------
void OwlCalendar::paint()
{
    OwlRect bounds = getClippedBounds();
    if (bounds.isEmpty())
    {
        return;
    }

    OwlDisplay b;
    OwlDimension dim = getDimensions();

    int fullW = dim.getWidth();
    int drawW = bounds.width;
    int drawH = bounds.height;
    int screenX = bounds.screenX;
    int screenY = bounds.screenY;

    bool isFocused = getState(sfFocused) || getState(sfSelected);

    attr_t textAttr = mapColor(palText, getColor());
    attr_t headerAttr = isFocused ? (COLOR_PAIR(3) | A_BOLD) : textAttr;
    attr_t selAttr = mapColor(palHotText, textAttr | A_REVERSE);

    // Rij 0: Navigatiebalk:  « <  Maand Jaar  > »
    if (0 >= bounds.offsetY && (0 - bounds.offsetY) < drawH)
    {
        b.moveChar(kbSpace, 0, fullW, headerAttr);
        b.moveStr("\xAB <", 0, headerAttr);          // Pos 0: jaar terug («), Pos 2: maand terug (<)
        b.moveStr("> \xBB", fullW - 3, headerAttr);  // Pos fullW-3: maand vooruit (>), Pos fullW-1: jaar vooruit (»)

        char headerBuf[32];
        std::snprintf(headerBuf, sizeof(headerBuf), "%s %d", monthNames[currentMonth - 1], currentYear);
        std::string headerStr(headerBuf);
        int titleX = std::max(4, (fullW - static_cast<int>(headerStr.size())) / 2);
        b.moveStr(headerStr, titleX, headerAttr);
        b.writeLine(screenY + (0 - bounds.offsetY), screenX, drawW, 1);
    }

    // Rij 1: Weekdagen
    if (1 >= bounds.offsetY && (1 - bounds.offsetY) < drawH)
    {
        b.moveChar(kbSpace, 0, fullW, textAttr);
        b.moveStr("Ma Di Wo Do Vr Za Zo", 2, textAttr);
        b.writeLine(screenY + (1 - bounds.offsetY), screenX, drawW, 1);
    }

    // Rij 2..7: Dagen van de maand (6 weken)
    int startCol = firstWeekdayOfMonth(currentYear, currentMonth);
    int totalDays = daysInMonth(currentYear, currentMonth);
    int dayNum = 1;

    for (int week = 0; week < 6; ++week)
    {
        int rowIdx = 2 + week;
        bool rowVisible = (rowIdx >= bounds.offsetY && (rowIdx - bounds.offsetY) < drawH);

        if (rowVisible)
        {
            b.moveChar(kbSpace, 0, fullW, textAttr);
        }

        for (int wd = 0; wd < 7; ++wd)
        {
            int cellIndex = week * 7 + wd;
            if (cellIndex >= startCol && dayNum <= totalDays)
            {
                if (rowVisible)
                {
                    char dayBuf[8];
                    std::snprintf(dayBuf, sizeof(dayBuf), "%2d", dayNum);
                    int posX = 2 + wd * 3;

                    if (dayNum == currentDay)
                    {
                        b.moveStr(dayBuf, posX, selAttr);
                    } else
                    {
                        b.moveStr(dayBuf, posX, textAttr);
                    }
                }
                ++dayNum;
            }
        }

        if (rowVisible)
        {
            b.writeLine(screenY + (rowIdx - bounds.offsetY), screenX, drawW, 1);
        }
    }

    // Rij 8: Snelle knop naar vandaag
    if (8 >= bounds.offsetY && (8 - bounds.offsetY) < drawH)
    {
        b.moveChar(kbSpace, 0, fullW, textAttr);
        b.moveStr("[ Vandaag ]", (fullW - 11) / 2, headerAttr);
        b.writeLine(screenY + (8 - bounds.offsetY), screenX, drawW, 1);
    }
}

//-----------------------------------------------------------------------------------
void OwlCalendar::handleEvent(OwlEvent* event)
{
    OwlDimension dim = getDimensions();
    int screenX = dim.getX();
    int screenY = dim.getY();
    for (OwlWindow* p = getParent(); p != nullptr; p = p->getParent())
    {
        screenX += p->getDimensions().getX();
        screenY += p->getDimensions().getY();
    }

    // 1. Muisafhandeling
    if (event->eventType == mouseEvent && event->mouseAction == mouseDown)
    {
        int relX = event->mouseX - screenX;
        int relY = event->mouseY - screenY;

        if (relX >= 0 && relX < dim.getWidth() && relY >= 0 && relY < dim.getHeight())
        {
            select();

            // Rij 0: Jaar / Maand navigatie (« <   Maand Jaar   > »)
            if (relY == 0)
            {
                if (relX == 0)
                {
                    changeYear(-1);
                } else if (relX == 2)
                {
                    changeMonth(-1);
                } else if (relX == dim.getWidth() - 3)
                {
                    changeMonth(1);
                } else if (relX == dim.getWidth() - 1)
                {
                    changeYear(1);
                }
                event->clear();
                return;
            }

            // Rij 2..7: Klik op een dag
            if (relY >= 2 && relY <= 7 && relX >= 2 && relX <= 22)
            {
                int week = relY - 2;
                int wd = (relX - 2) / 3;
                int cellIndex = week * 7 + wd;
                int startCol = firstWeekdayOfMonth(currentYear, currentMonth);
                int totalDays = daysInMonth(currentYear, currentMonth);
                int clickedDay = cellIndex - startCol + 1;

                if (clickedDay >= 1 && clickedDay <= totalDays)
                {
                    currentDay = clickedDay;
                    if (onSelect != nullptr)
                    {
                        onSelect(getDate());
                    }
                }
                event->clear();
                return;
            }
            // Rij 8: Klik op [ Vandaag ]
            if (relY == 8)
            {
                setToday();
                if (onSelect != nullptr)
                {
                    onSelect(getDate());
                }
                event->clear();
                return;
            }
        }
    }
    // 2. Toetsenbordnavigatie
    if (event->eventType == keyEvent)
    {
        switch (event->key)
        {
        case kbLeft:
            moveDayBy(-1);
            event->clear();
            return;
        case kbRight:
            moveDayBy(1);
            event->clear();
            return;
        case kbUp:
            moveDayBy(-7);
            event->clear();
            return;
        case kbDown:
            moveDayBy(7);
            event->clear();
            return;
        case kbPrevPage:
        case '-':
            changeMonth(-1);
            event->clear();
            return;
        case kbNextPage:
        case '+':
            changeMonth(1);
            event->clear();
            return;
        case '[':
            changeYear(-1);
            event->clear();
            return;
        case ']':
            changeYear(1);
            event->clear();
            return;
        case 't':
        case 'T':
            setToday();
            event->clear();
            return;
        case kbEnter:
        case kbReturn:
        case kbKeyEnter:
            if (onSelect != nullptr)
            {
                onSelect(getDate());
            }
            event->clear();
            return;
        default:
            break;
        }
    }
}