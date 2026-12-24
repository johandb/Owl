//-----------------------------------------------------------------------------------
// Program   : OwlEditor.h
//
// Doel      : Multi-line text editor view for Owl (C++14 compatible)
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlEditor) && !defined(__OwlEditor)
#define __OwlEditor

#include <string>
#include <vector>

namespace owl
{
    class OwlEditor : public OwlWindow
    {
    public:
        OwlEditor(int x, int y, int height, int width);
        virtual ~OwlEditor();

        void setText(const std::string& text);
        std::string getText() const;
        void clear();

        bool loadFromFile(const std::string& path);
        bool saveToFile(const std::string& path);

        bool isModified() const;
        void setModified(bool flag);
        const std::string& getFilePath() const;

        int getCursorRow() const;
        int getCursorCol() const;

        bool hasSelection() const;
        void clearSelection();
        void toggleSelectionAnchor();
        std::string getSelectedText() const;
        void copySelection();
        void cutSelection();
        void pasteClipboard();

        virtual void paint() override;
        virtual void handleEvent(OwlEvent* event) override;
        virtual void onResize(int oldW, int oldH, int newW, int newH) override;

    protected:
        void ensureCursorVisible();
        void insertChar(char ch);
        void insertNewLine();
        void handleBackspace();
        void handleDelete();
        bool getOrderedSelection(int& startRow, int& startCol, int& endRow, int& endCol) const;
        void deleteSelection();
        void insertTextAtCursor(const std::string& text);

        std::vector<std::string> lines;
        int cursorRow;
        int cursorCol;
        int topRow;
        int leftCol;
        bool modified;
        std::string filePath;

        bool selecting;
        int anchorRow;
        int anchorCol;
        static std::string clipboard;
    };
}

#endif
