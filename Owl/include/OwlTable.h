//-----------------------------------------------------------------------------------
// Program   : OwlTable.h
//
// Doel      : Interface for the OwlTable class (kolommen + H/V scrollen)
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlTable) && !defined(__OwlTable)
#define __OwlTable

#include <functional>
#include <string>
#include <vector>

namespace owl
{

    struct OwlTableColumn
    {
        std::string title;
        int width;
    };

    class OwlTable : public OwlWindow
    {
    public:
        using RowRow = std::vector<std::string>;
        using ActivateCallback = std::function<void(int, int, const std::string&)>;

        OwlTable(int x, int y, int width, int height);
        virtual ~OwlTable();

        virtual void paint() override;
        virtual void handleEvent(OwlEvent* event) override;

        void setColumns(const std::vector<OwlTableColumn>& cols);
        void addColumn(const std::string& title, int width);

        void setRows(const std::vector<RowRow>& newRows);
        void addRow(const RowRow& row);
        void clearRows();
        const std::vector<RowRow>& getRows() const;

        int getSelectedRow() const;
        void setSelectedRow(int row);
        int getSelectedCol() const;
        void setSelectedCol(int col);
        std::string getCell(int row, int col) const;

        void setOnActivate(ActivateCallback callback);

        virtual size_t dataSize() const override;
        virtual size_t dataAlign() const override;
        virtual void getRecord(void* rec) override;
        virtual void setRecord(const void* rec) override;

    private:
        int getColStartOffset(int col) const;
        int getColEndOffset(int col) const;
        std::string buildHeaderLine() const;
        std::string buildSeparatorLine() const;
        std::string buildDataLine(int rowIndex) const;
        void ensureVisible();

        std::vector<OwlTableColumn> columns;
        std::vector<RowRow> rows;
        int selectedRow;
        int selectedCol;
        int topRow;
        int leftCol;
        ActivateCallback onActivate;
    };

}

#endif
