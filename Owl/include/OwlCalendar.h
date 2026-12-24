//-----------------------------------------------------------------------------------
// Program   : OwlCalendar.h
//
// Doel      : Calendar control for selecting year, month and day
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlCalendar) && !defined(__OwlCalendar)
#define __OwlCalendar

#include <string>
#include <functional>

namespace owl
{
    struct OwlDate
    {
        int year = 2026;
        int month = 1; // 1..12
        int day = 1;   // 1..31
    };

    class OwlCalendar : public OwlWindow
    {
    public:
        OwlCalendar(int x, int y, int year = 0, int month = 0, int day = 0);
        virtual ~OwlCalendar();

        void setDate(int year, int month, int day);
        void setToday();
        OwlDate getDate() const;

        int getYear() const { return currentYear; }
        int getMonth() const { return currentMonth; }
        int getDay() const { return currentDay; }

        // Callback wanneer een datum wordt aangeklikt of met Enter gekozen
        void setOnSelect(std::function<void(const OwlDate&)> callback);

        virtual void paint() override;
        virtual void handleEvent(OwlEvent* event) override;

        // Ondersteuning voor OwlDialog getRecord / setRecord
        virtual size_t dataSize() const override { return sizeof(OwlDate); }
        virtual size_t dataAlign() const override { return alignof(OwlDate); }
        virtual void getRecord(void* rec) override;
        virtual void setRecord(const void* rec) override;

    private:
        int daysInMonth(int year, int month) const;
        int firstWeekdayOfMonth(int year, int month) const; // 0 = Maandag .. 6 = Zondag
        void changeMonth(int delta);
        void changeYear(int delta);
        void moveDayBy(int deltaDays);

        int currentYear;
        int currentMonth;
        int currentDay;
        std::function<void(const OwlDate&)> onSelect;
    };
}

#endif
