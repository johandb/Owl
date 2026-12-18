//-----------------------------------------------------------------------------------
// Program   : OwlList.h
//
// Doel      : Interface for the OwlList class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlList) && !defined(__OwlList)
#define __OwlList

#include <functional>
#include <string>
#include <vector>

namespace owl
{

    enum class OwlListSelectionMode
    {
        Single,
        Multi
    };

    enum class OwlListRecordType
    {
        Text,
        Index
    };

    class OwlList : public OwlWindow
    {
    public:
        using ActionCallback = std::function<void(int, const std::string&)>;

        OwlList(int x, int y, int width, int height,
            OwlListSelectionMode selMode = OwlListSelectionMode::Single,
            OwlListRecordType recType = OwlListRecordType::Text);
        virtual ~OwlList();

        virtual void paint();
        virtual void handleEvent(OwlEvent* event);

        void setItems(const std::vector<std::string>& newItems);
        void addItem(const std::string& item);
        void clearItems();
        const std::vector<std::string>& getItems() const;

        int getSelectedIndex() const;
        void setSelectedIndex(int index);
        std::string getSelectedItem() const;
        void setSelectedItem(const std::string& text);

        void setSelectionMode(OwlListSelectionMode mode);
        OwlListSelectionMode getSelectionMode() const;
        bool isItemMarked(int index) const;
        void toggleItemMarked(int index);
        void clearMarkedItems();
        std::vector<int> getMarkedIndices() const;
        std::vector<std::string> getMarkedItems() const;

        void setRecordType(OwlListRecordType type);
        OwlListRecordType getRecordType() const;

        void setOnActivate(ActionCallback callback);

        virtual size_t dataSize() const override;
        virtual size_t dataAlign() const override;
        virtual void getRecord(void* rec) override;
        virtual void setRecord(const void* rec) override;

    private:
        void ensureVisible();

        std::vector<std::string> items;
        std::vector<bool> marked;
        int selectedIndex;
        int topIndex;
        OwlListSelectionMode selectionMode;
        OwlListRecordType recordType;
        ActionCallback onActivate;
    };

}

#endif
