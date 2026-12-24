//-----------------------------------------------------------------------------------
// Program   : OwlComboBox.h
//
// Doel      : Interface for the OwlComboBox class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#if defined(Uses_OwlComboBox) && !defined(__OwlComboBox)
#define __OwlComboBox

#include <functional>
#include <string>
#include <vector>

namespace owl
{
    class OwlComboBox : public OwlWindow
    {
    public:
        using ChangeCallback = std::function<void(int index, const std::string& text)>;

        OwlComboBox(int x, int y, int h, int w, std::string title = "", bool editable = false);
        ~OwlComboBox() override = default;

        // Itembeheer
        void addItem(const std::string& item);
        void setItems(const std::vector<std::string>& items);
        void clearItems();
        std::size_t itemCount() const noexcept { return items_.size(); }

        // Selectie en tekst
        int selectedIndex() const noexcept { return selectedIndex_; }
        void setSelectedIndex(int index);
        std::string text() const;
        void setText(const std::string& value);

        // Dropdown-status en gedrag
        using OwlWindow::close;
        bool isOpen() const noexcept { return open_; }
        void open();
        void close(bool commitHighlight = false);

        void setEditable(bool editable) noexcept { editable_ = editable; }
        bool isEditable() const noexcept { return editable_; }

        void setOnChange(ChangeCallback cb) { onChange_ = std::move(cb); }

        void paint() override;
        void handleEvent(OwlEvent* event) override;

        size_t dataSize() const override;
        size_t dataAlign() const override;
        void getRecord(void* rec) override;
        void setRecord(const void* rec) override;

    private:
        void handleKeyEvent(OwlEvent* event);
        void handleMouseEvent(OwlEvent* event);
        void rebuildFilter();
        void ensureHighlightVisible(int maxDropRows);
        void commitSelection(int itemIndex);
        std::string fitText(const std::string& s, int maxCols) const;

        bool editable_ = false;
        bool open_ = false;

        std::vector<std::string> items_;
        std::vector<int> visibleIndices_;

        std::string inputText_;
        int selectedIndex_ = -1;
        int highlightPos_ = 0;
        int scrollOffset_ = 0;

        ChangeCallback onChange_;
    };
}

#endif