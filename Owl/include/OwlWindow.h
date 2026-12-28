//-----------------------------------------------------------------------------------
// Program   : OwlWindow.h
//
// Doel      : Interface for the OwlWindow class
//
// Author    : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlWindow) && !defined( __OwlWindow)
#define __OwlWindow

#include <string>
#include <list>

//-----------------------------------------------------------------------------------
namespace owl
{

struct OwlEvent;

const int
	sfVisible = 0x001,
	sfActive = 0x002,
	sfSelected = 0x004,
	sfFocused = 0x008,
	sfDragging = 0x010,
	sfDisabled = 0x020,
	sfModal = 0x040,
    sfSelectable = 0x080,
    sfTopLevel = 0x100,
    sfResizing = 0x200,
    sfDefault = 0x400
	;

// Grow-vlaggen voor automatisch meeschalen bij resizen
enum GrowFlags
{
    gfNone = 0x00,
    gfGrowLoX = 0x01, // Linkerkant beweegt mee met breedteverandering (bijv. knop rechtsonder)
    gfGrowLoY = 0x02, // Bovenkant beweegt mee met hoogteverandering (bijv. knop onderaan)
    gfGrowHiX = 0x04, // Rechterkant groeit mee met breedte (bijv. tekstveld horizontaal)
    gfGrowHiY = 0x08, // Onderkant groeit mee met hoogte (bijv. editor of listbox verticaal)
    gfGrowAll = gfGrowLoX | gfGrowLoY | gfGrowHiX | gfGrowHiY,
    gfGrowRel = 0x10  // Optioneel: proportioneel meeschalen
};

struct OwlRect
{
    int screenX = 0; // Absolute X-positie op het scherm
    int screenY = 0; // Absolute Y-positie op het scherm
    int width = 0;   // Zichtbare breedte (geclipt tegen parents)
    int height = 0;  // Zichtbare hoogte (geclipt tegen parents)
    int offsetX = 0; // Hoeveel kolommen links zijn afgesneden
    int offsetY = 0; // Hoeveel rijen boven zijn afgesneden

    bool isEmpty() const { return width <= 0 || height <= 0; }
};

//-------------------------------------------------------------------------------
class OwlWindowAttr
{

private:
    std::string title;
    OwlDimension dimension;
    attr_t* buf;
    attr_t color;
    attr_t frameColor;
	int state;

    friend class OwlWindow;
};

//--------------------------------------------------------------------
typedef std::list<OwlWindow*> OwlWindowList;
typedef OwlWindowList::const_iterator WL;

//-------------------------------------------------------------------------------
class OwlWindow
{
public:
    OwlWindow();
	OwlWindow(OwlDimension dim, std::string title = "");
    OwlWindow(int x, int y, int h, int w, std::string title = "");
    virtual ~OwlWindow();

    virtual void paint();
	void insert(OwlWindow* child);
    void remove(OwlWindow* child);

    virtual void handleEvent(OwlEvent* event);

    void select();
    OwlWindow* selectNext();
    OwlWindow* selectPrev();
    void setState(int aState, bool enable);
    bool getState(int aState) const;

    void endModal(int command);
    int getModalResult() const;
    bool isModalRunning() const;
    void setModalRunning(bool running);
    virtual void close();

    void setFocus(OwlWindow* win);
    void moveTo(int newX, int newY);
    virtual void onResize(int /*newWidth*/, int /*newHeight*/) {}

	std::string toString() const;

    void setPalette(const OwlColorPalette& pal);
    const OwlColorPalette& getPalette() const;
    attr_t mapColor(size_t role, attr_t fallback = 0) const;

    bool containsPoint(int px, int py) const;
    OwlWindow* handleMouseClick(int px, int py);

    // Getters
    OwlRect getClippedBounds() const;
    OwlDimension getDimensions() const;
    std::string getTitle() const;
    attr_t getColor() const;
    attr_t getFrameColor() const;
    void setDimensions(const OwlDimension& dim);
    OwlWindow* getParent() const;

    // Setters
    void setColor(const attr_t color);
	void setTitle(const std::string title);

    virtual size_t dataSize() const;
    virtual size_t dataAlign() const;
    virtual void getRecord(void* rec);
    virtual void setRecord(const void* rec);

    void setGrowMode(int mode) { growMode = mode; }
    int getGrowMode() const { return growMode; }

    virtual void onResize(int oldW, int oldH, int newW, int newH);

    friend class OwlDesktop;

protected:
    void saveWindow();
    void restoreWindow();
    void initialize(int x, int y, int h, int w, std::string title);

    OwlWindowAttr winattr;
	OwlWindow* parent;
	OwlWindowList childList;
    OwlWindow* current;

    bool modalRunning;
    int modalResult;
    OwlColorPalette palette;
    int growMode = gfNone;
};

}

#endif

