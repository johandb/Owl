//-----------------------------------------------------------------------------------
// Program   : OwlFileDialog.cpp
//
// Doel      : Implementation for OwlFileDialog class (C++11/C++14 compatible)
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlFileDialog
#define Uses_OwlDialog
#define Uses_OwlLabel
#define Uses_OwlInputLine
#define Uses_OwlList
#define Uses_OwlButton
#define Uses_OwlEvent
#define Uses_OwlDesktop
#define Uses_OwlApplication

#include <Owl.h>
#include <algorithm>
#include <cctype>
#include <sys/stat.h>
#include <vector>

#ifdef _WIN32
#include <direct.h>
#include <io.h>
#else
#include <dirent.h>
#include <unistd.h>
#endif

using namespace owl;

namespace
{
    bool isDirPath(const std::string& path)
    {
        struct stat st;
        return stat(path.c_str(), &st) == 0 && (st.st_mode & S_IFDIR) != 0;
    }

    bool isAbsolutePath(const std::string& path)
    {
        if (path.empty())
        {
            return false;
        }
        if (path[0] == '/' || path[0] == '\\')
        {
            return true;
        }
#ifdef _WIN32
        if (path.size() >= 2 && std::isalpha(static_cast<unsigned char>(path[0])) && path[1] == ':')
        {
            return true;
        }
#endif
        return false;
    }

    std::string getWorkingDir()
    {
        char buf[1024];
#ifdef _WIN32
        if (_getcwd(buf, sizeof(buf)) != nullptr)
        {
            return std::string(buf);
        }
#else
        if (getcwd(buf, sizeof(buf)) != nullptr)
        {
            return std::string(buf);
        }
#endif
        return ".";
    }

    std::string joinPath(const std::string& dir, const std::string& name)
    {
        if (dir.empty())
        {
            return name;
        }
        char last = dir.back();
        if (last == '/' || last == '\\')
        {
            return dir + name;
        }
#ifdef _WIN32
        return dir + "\\" + name;
#else
        return dir + "/" + name;
#endif
    }

    std::string parentDir(const std::string& dir)
    {
        std::string trimmed = dir;
#ifdef _WIN32
        while (trimmed.size() > 3 && (trimmed.back() == '/' || trimmed.back() == '\\'))
        {
            trimmed.pop_back();
        }
#else
        while (trimmed.size() > 1 && (trimmed.back() == '/' || trimmed.back() == '\\'))
        {
            trimmed.pop_back();
        }
#endif
        size_t pos = trimmed.find_last_of("/\\");
        if (pos == std::string::npos)
        {
            return dir;
        }
        if (pos == 0)
        {
            return trimmed.substr(0, 1);
        }
#ifdef _WIN32
        if (pos == 2 && trimmed[1] == ':')
        {
            return trimmed.substr(0, 3);
        }
#endif
        return trimmed.substr(0, pos);
    }
}

//-----------------------------------------------------------------------------------
OwlFileDialog::OwlFileDialog(
    const std::string& title,
    const std::string& initialFilter,
    const std::string& initialDir)
    : OwlDialog(18, 54, title),
    filter(initialFilter.empty() ? "*.*" : initialFilter),
    fileInput(nullptr),
    fileList(nullptr)
{
    if (!initialDir.empty() && isDirPath(initialDir))
    {
        currentDir = initialDir;
    }
    else
    {
        currentDir = getWorkingDir();
    }

    fileInput = new OwlInputLine(12, 2, 38);
    fileInput->setData(filter);

    fileList = new OwlList(
        2, 5, 48, 8,
        OwlListSelectionMode::Single,
        OwlListRecordType::Text
    );
    fileList->setOnActivate([this](int index, const std::string& text) {
        (void)index;
        activateEntry(text);
    });

    insert(new OwlLabel(2, 2, "~B~estand:", fileInput));
    insert(fileInput);
    insert(new OwlLabel(2, 4, "~M~ap & bestanden:", fileList));
    insert(fileList);

    insert(new OwlButton(14, 14, 11, "~O~K", true, this, &OwlFileDialog::confirmSelection));
    insert(new OwlButton(29, 14, 12, "~C~ancel", cmCancel));

    refreshEntries();
}

//-----------------------------------------------------------------------------------
OwlFileDialog::~OwlFileDialog()
{
}

//-----------------------------------------------------------------------------------
bool OwlFileDialog::matchesFilter(const std::string& fileName, const std::string& pattern)
{
    if (pattern.empty() || pattern == "*" || pattern == "*.*")
    {
        return true;
    }

    size_t nIdx = 0;
    size_t pIdx = 0;
    size_t starIdx = std::string::npos;
    size_t matchIdx = 0;

    while (nIdx < fileName.size())
    {
        char nc = static_cast<char>(std::tolower(static_cast<unsigned char>(fileName[nIdx])));
        char pc = (pIdx < pattern.size())
            ? static_cast<char>(std::tolower(static_cast<unsigned char>(pattern[pIdx])))
            : '\0';

        if (pIdx < pattern.size() && (pc == '?' || pc == nc))
        {
            ++nIdx;
            ++pIdx;
        }
        else if (pIdx < pattern.size() && pc == '*')
        {
            starIdx = pIdx++;
            matchIdx = nIdx;
        }
        else if (starIdx != std::string::npos)
        {
            pIdx = starIdx + 1;
            nIdx = ++matchIdx;
        }
        else
        {
            return false;
        }
    }

    while (pIdx < pattern.size() && pattern[pIdx] == '*')
    {
        ++pIdx;
    }

    return pIdx == pattern.size();
}

//-----------------------------------------------------------------------------------
void OwlFileDialog::refreshEntries()
{
    std::vector<std::string> dirs;
    std::vector<std::string> files;

    std::string up = parentDir(currentDir);
    if (up != currentDir)
    {
        dirs.push_back("..");
    }

#ifdef _WIN32
    _finddata_t fd;
    intptr_t handle = _findfirst(joinPath(currentDir, "*").c_str(), &fd);
    if (handle != -1)
    {
        do
        {
            std::string name = fd.name;
            if (name == "." || name == "..")
            {
                continue;
            }
            if ((fd.attrib & _A_SUBDIR) != 0)
            {
                dirs.push_back("[" + name + "]");
            }
            else if (matchesFilter(name, filter))
            {
                files.push_back(name);
            }
        } while (_findnext(handle, &fd) == 0);
        _findclose(handle);
    }
#else
    DIR* dp = opendir(currentDir.c_str());
    if (dp != nullptr)
    {
        while (struct dirent* ent = readdir(dp))
        {
            std::string name = ent->d_name;
            if (name == "." || name == "..")
            {
                continue;
            }
            std::string full = joinPath(currentDir, name);
            if (isDirPath(full))
            {
                dirs.push_back("[" + name + "]");
            }
            else if (matchesFilter(name, filter))
            {
                files.push_back(name);
            }
        }
        closedir(dp);
    }
#endif

    auto caseInsensitiveLess = [](const std::string& a, const std::string& b) {
        return std::lexicographical_compare(
            a.begin(), a.end(),
            b.begin(), b.end(),
            [](unsigned char c1, unsigned char c2) {
            return std::tolower(c1) < std::tolower(c2);
        }
        );
    };

    if (dirs.size() > 1 && dirs[0] == "..")
    {
        std::sort(dirs.begin() + 1, dirs.end(), caseInsensitiveLess);
    }
    else
    {
        std::sort(dirs.begin(), dirs.end(), caseInsensitiveLess);
    }
    std::sort(files.begin(), files.end(), caseInsensitiveLess);

    std::vector<std::string> items;
    items.reserve(dirs.size() + files.size());
    items.insert(items.end(), dirs.begin(), dirs.end());
    items.insert(items.end(), files.begin(), files.end());

    fileList->setItems(items);
}

//-----------------------------------------------------------------------------------
void OwlFileDialog::activateEntry(const std::string& entry)
{
    if (entry == "..")
    {
        currentDir = parentDir(currentDir);
        refreshEntries();
        return;
    }

    if (entry.size() >= 2 && entry.front() == '[' && entry.back() == ']')
    {
        std::string subDir = entry.substr(1, entry.size() - 2);
        currentDir = joinPath(currentDir, subDir);
        refreshEntries();
        return;
    }

    fileInput->setData(entry);
    selectedPath = joinPath(currentDir, entry);
    endModal(cmOK);
}

//-----------------------------------------------------------------------------------
void OwlFileDialog::confirmSelection()
{
    std::string input = fileInput->getData();
    bool hasWildcard = (input.find('*') != std::string::npos || input.find('?') != std::string::npos);

    if (hasWildcard && input != filter)
    {
        filter = input;
        refreshEntries();
        return;
    }

    if (input.empty() || hasWildcard)
    {
        if (fileList != nullptr && fileList->getSelectedIndex() >= 0)
        {
            std::string selected = fileList->getSelectedItem();
            if (!selected.empty())
            {
                activateEntry(selected);
            }
        }
        return;
    }

    if (input == "..")
    {
        currentDir = parentDir(currentDir);
        fileInput->setData(filter);
        refreshEntries();
        return;
    }

    std::string candidate = isAbsolutePath(input) ? input : joinPath(currentDir, input);
    if (isDirPath(candidate))
    {
        currentDir = candidate;
        fileInput->setData(filter);
        refreshEntries();
        return;
    }

    selectedPath = candidate;
    endModal(cmOK);
}

//-----------------------------------------------------------------------------------
void OwlFileDialog::handleEvent(OwlEvent* event)
{
    OwlDialog::handleEvent(event);

    if (event->eventType == commandEvent && event->command == cmOK)
    {
        event->clear();
        confirmSelection();
    }
}

//-----------------------------------------------------------------------------------
std::string OwlFileDialog::getSelectedPath() const
{
    return selectedPath;
}

//-----------------------------------------------------------------------------------
std::string OwlFileDialog::getCurrentDir() const
{
    return currentDir;
}

//-----------------------------------------------------------------------------------
bool owl::fileDialog(
    std::string& outPath,
    const std::string& title,
    const std::string& initialFilter,
    const std::string& initialDir)
{
    OwlDesktop* desk = OwlApplication::getInstance()->getDesktop();
    OwlFileDialog* dlg = new OwlFileDialog(title, initialFilter, initialDir);
    int result = desk->execView(dlg, false);
    bool ok = (result == cmOK);
    if (ok)
    {
        outPath = dlg->getSelectedPath();
    }
    delete dlg;
    return ok;
}