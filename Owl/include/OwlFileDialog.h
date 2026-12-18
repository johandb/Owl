//-----------------------------------------------------------------------------------
// Program   : OwlFileDialog.h
//
// Doel      : File selection dialog for Owl (C++11/C++14 compatible)
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlFileDialog) && !defined(__OwlFileDialog)
#define __OwlFileDialog

#include <string>
#include <vector>

namespace owl
{
    class OwlInputLine;
    class OwlList;

    class OwlFileDialog : public OwlDialog
    {
    public:
        OwlFileDialog(
            const std::string& title = "Open bestand",
            const std::string& initialFilter = "*.*",
            const std::string& initialDir = ""
        );
        virtual ~OwlFileDialog();

        virtual void handleEvent(OwlEvent* event) override;

        std::string getSelectedPath() const;
        std::string getCurrentDir() const;
        void confirmSelection();

    private:
        void refreshEntries();
        void activateEntry(const std::string& entry);
        static bool matchesFilter(const std::string& fileName, const std::string& pattern);

        std::string currentDir;
        std::string filter;
        std::string selectedPath;

        OwlInputLine* fileInput;
        OwlList* fileList;
    };

    // Handige helper-functie (vergelijkbaar met owl::messageBox)
    bool fileDialog(
        std::string& outPath,
        const std::string& title = "Open bestand",
        const std::string& initialFilter = "*.*",
        const std::string& initialDir = ""
    );
}

#endif
