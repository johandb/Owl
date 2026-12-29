//-----------------------------------------------------------------------------------
// Program    : OwlWindow.cpp
//
// Doel       : Implementation for OwlWindow class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#define Uses_OwlWindow
#define Uses_OwlEvent
#define Uses_OwlApplication 
#define Uses_OwlColorPalette

#include <Owl.h>
#include <algorithm>

using namespace owl;

namespace
{
	size_t alignUp(size_t offset, size_t alignment)
	{
		if (alignment <= 1)
		{
			return offset;
		}
		size_t remainder = offset % alignment;
		return (remainder == 0) ? offset : (offset + alignment - remainder);
	}
}

//-----------------------------------------------------------------------------------
OwlWindow::OwlWindow()
{
	initialize(0, 0, 0, 0, "");
}

//-----------------------------------------------------------------------------------
OwlWindow::OwlWindow(int x, int y, int h, int w, std::string title)
{
	initialize(x, y, h, w, title);
}

//-----------------------------------------------------------------------------------
OwlWindow::OwlWindow(OwlDimension dim, std::string title)
{
	initialize(dim.getX(), dim.getY(), dim.getHeight(), dim.getWidth(), title);
}

//-----------------------------------------------------------------------------------
OwlWindow::~OwlWindow()
{
	OWL_DEBUG("OwlWindow::~OwlWindow() : " << getTitle());

	OwlApplication* app = OwlApplication::getInstance();
	if (app != nullptr)
	{
		app->removeEventsForTarget(this);
	}

	// Cleanup child list
	for (WL w = childList.begin(); w != childList.end(); ++w)
	{
		OwlWindow* win = (*w);
		OWL_DEBUG("Cleanup window : " << win->getTitle());
		win->restoreWindow();
		delete win;
	}
	childList.clear();

	if (winattr.buf != nullptr)
	{
		OWL_DEBUG("OwlWindow::~OwlWindow() : delete winattr.buf");
		delete[] winattr.buf;
		winattr.buf = nullptr;
	}
}

//--------------------------------------------------------------------
void OwlWindow::initialize(int x, int y, int h, int w, std::string title)
{
	parent = 0;
	current = 0; 
	modalResult = 0;
	modalRunning = 0;

	winattr.title = title;
	winattr.dimension.setX(x);
	winattr.dimension.setY(y); 
	winattr.dimension.setHeigth(h);
	winattr.dimension.setWidth(w);
	winattr.color = cWindow;
	winattr.state = 0; 
	winattr.buf = new attr_t[(h + 1) * (w + 1)];
	setState(sfSelectable, true);

	saveWindow();
}

//--------------------------------------------------------------------
void OwlWindow::saveWindow()
{
    OwlDisplay d;
    OwlDimension dimension = winattr.dimension;
    attr_t* ptr = winattr.buf;

    for (int y = 0; y <= dimension.getHeight(); y++)
    {
        for (int x = 0; x < dimension.getWidth(); x++)
        {
            *ptr++ = d.getCharAt(dimension.getY() + y, dimension.getX() + x);
        }
    }
}

//--------------------------------------------------------------------
void OwlWindow::restoreWindow()
{
    OwlDisplay b;
    OwlDimension dimension = winattr.dimension;
    attr_t* ptr = winattr.buf;

    for (int y = 0; y <= dimension.getHeight(); y++)
    {
        for (int x = 0; x < dimension.getWidth(); x++)
        {
            b.putChar(dimension.getY() + y, dimension.getX() + x, *ptr++);
        }
    }
    b.show();
}

//--------------------------------------------------------------------
//--------------------------------------------------------------------
void OwlWindow::moveTo(int newX, int newY)
{
	winattr.dimension.setX(newX);
	winattr.dimension.setY(newY);
}

//--------------------------------------------------------------------
void OwlWindow::setFocus(OwlWindow* win)
{
	if (win == nullptr || !win->getState(sfSelectable))
	{
		return;
	}

	auto it = std::find(childList.begin(), childList.end(), win);
	if (it == childList.end())
	{
		return;
	}

	win->select();
}

//-----------------------------------------------------------------------------------
void OwlWindow::handleEvent(OwlEvent* event)
{
	if (event == nullptr || event->eventType == noEvent)
	{
		return;
	}

	// 1. Eerst het actieve child-venster of control
	OwlWindow* handledBy = current;
	if (handledBy != nullptr)
	{
		handledBy->handleEvent(event);
	}

	// 2. Broadcast naar overige children (zoals OwlLabel, OwlActionLabel en niet-actieve OwlButton)
	if (event->eventType != noEvent)
	{
		for (WL it = childList.begin(); it != childList.end(); ++it)
		{
			OwlWindow* child = *it;
			if (child != nullptr && child != handledBy)
			{
				child->handleEvent(event);
				if (event->eventType == noEvent)
				{
					break;
				}
			}
		}
	}

	// 3. TAB- en Shift+TAB-navigatie (alleen binnen vensters/dialogen, niet op de desktop zelf)
	if (event->eventType == keyEvent && parent != nullptr)
	{
		if (event->key == kbTab)
		{
			if (selectNext() != nullptr)
			{
				event->clear();
			}
		} else if (event->key == kbShiftTab)
		{
			if (selectPrev() != nullptr)
			{
				event->clear();
			}
		}
	}
}

//--------------------------------------------------------------------
void OwlWindow::insert(OwlWindow* child)
{
	if (child == nullptr)
	{
		return;
	}

	child->parent = this;
	childList.push_back(child);

	// Alleen het eerste selecteerbare child krijgt automatisch focus
	if (child->getState(sfSelectable) && current == nullptr)
	{
		child->select();
	}
}

//--------------------------------------------------------------------
void OwlWindow::remove(OwlWindow* child)
{
	if (child == nullptr)
		return;

	childList.remove(child);
	child->parent = nullptr;

	// Als het verwijderde venster het actieve venster was, herstel de focus
	if (current == child)
	{
		current = nullptr;

		// Zoek van achter naar voren (hoogste Z-order) het vorige selecteerbare venster
		for (auto rit = childList.rbegin(); rit != childList.rend(); ++rit)
		{
			OwlWindow* prev = *rit;
			if (prev != nullptr && prev->getState(sfSelectable))
			{
				prev->select();
				break;
			}
		}
	}
}

//--------------------------------------------------------------------
void OwlWindow::select()
{
	if (parent != nullptr)
	{
		if (parent->current != nullptr && parent->current != this)
		{
			parent->current->setState(sfSelected | sfFocused, false);
		}

		parent->current = this;
		setState(sfSelected | sfFocused, true);

		// Alleen top-level vensters naar de voorgrond brengen;
		// controls behouden hun vaste TAB-volgorde in childList.
		if (getState(sfTopLevel))
		{
			parent->childList.remove(this);
			parent->childList.push_back(this);
		}
	}
}

//--------------------------------------------------------------------
OwlWindow* OwlWindow::selectNext()
{
	if (childList.empty())
		return nullptr;

	auto startIt = std::find(childList.begin(), childList.end(), current);
	auto it = startIt;

	// Loop maximaal één keer de hele lijst door op zoek naar het volgende selecteerbare venster
	for (size_t i = 0; i < childList.size(); ++i)
	{
		if (it == childList.end())
			it = childList.begin();
		else
		{
			++it;
			if (it == childList.end())
				it = childList.begin();
		}

		OwlWindow* candidate = *it;
		if (candidate != nullptr && candidate->getState(sfSelectable))
		{
			candidate->select();
			return candidate;
		}
	}
	return nullptr;
}

//--------------------------------------------------------------------
OwlWindow* OwlWindow::selectPrev()
{
	if (childList.empty())
		return nullptr;

	auto it = std::find(childList.begin(), childList.end(), current);

	// Loop maximaal één keer achteruit de hele lijst door op zoek naar het vorige selecteerbare venster
	for (size_t i = 0; i < childList.size(); ++i)
	{
		if (it == childList.begin() || it == childList.end())
			it = childList.end();
		--it;

		OwlWindow* candidate = *it;
		if (candidate != nullptr && candidate->getState(sfSelectable))
		{
			candidate->select();
			return candidate;
		}
	}
	return nullptr;
}

//--------------------------------------------------------------------
void OwlWindow::setState(int aState, bool enable)
{
	if (enable)
		winattr.state |= aState;
	else
		winattr.state &= ~aState;
}

//--------------------------------------------------------------------
bool OwlWindow::getState(int aState) const
{
	return (winattr.state & aState) != 0;
}

//--------------------------------------------------------------------
void OwlWindow::setModalRunning(bool running)
{
	modalRunning = running;
}

//--------------------------------------------------------------------
OwlWindow* OwlWindow::getParent() const
{
	return parent;
}

//--------------------------------------------------------------------
void OwlWindow::close()
{
	if (isModalRunning())
	{
		endModal(cmClose);
		return;
	}

	if (parent != nullptr)
	{
		OwlWindow* p = parent;
		p->remove(this);
		restoreWindow();
		delete this;
	}
}

//--------------------------------------------------------------------
void OwlWindow::paint()
{
	OwlDisplay b;
	OwlDimension dimension = winattr.dimension;
	attr_t bgColor = mapColor(palBackground);

	OWL_DEBUG("OwlWindow::paint : " << getTitle() << " - "
		<< "y = " << dimension.getY() << ", "
		<< "x = " << dimension.getX() << ", "
		<< "h = " << dimension.getHeight() << ", "
		<< "w = " << dimension.getWidth() << ", "
		<< "color = " << bgColor);

	b.moveChar(kbSpace, 0, dimension.getWidth(), bgColor);
	b.writeLine(dimension.getY(), dimension.getX(), dimension.getWidth(), dimension.getHeight());

	// Paint sub views
	for (WL w = childList.begin(); w != childList.end(); ++w)
	{
		OwlWindow* win = (*w);
		win->paint();
	}
}

//--------------------------------------------------------------------
void OwlWindow::endModal(int command)
{
	modalResult = command;
	modalRunning = false;
}

//--------------------------------------------------------------------
OwlRect OwlWindow::getClippedBounds() const
{
	OwlDimension dim = winattr.dimension;
	int sx = dim.getX();
	int sy = dim.getY();

	for (const OwlWindow* p = parent; p != nullptr; p = p->parent)
	{
		sx += p->winattr.dimension.getX();
		sy += p->winattr.dimension.getY();
	}

	int left = sx;
	int top = sy;
	int right = sx + dim.getWidth();
	int bottom = sy + dim.getHeight();

	// Clip tegen alle bovenliggende parent-vensters
	int pScreenX = sx - dim.getX();
	int pScreenY = sy - dim.getY();

	for (const OwlWindow* p = parent; p != nullptr; p = p->parent)
	{
		OwlDimension pDim = p->winattr.dimension;

		// Top-level vensters (frames/dialogen) hebben een 1-karakter rand rondom
		int border = p->getState(sfTopLevel) ? 1 : 0;

		int clipLeft = pScreenX + border;
		int clipTop = pScreenY + border;
		int clipRight = pScreenX + pDim.getWidth() - border;
		int clipBottom = pScreenY + pDim.getHeight() - border;

		if (clipLeft > left) left = clipLeft;
		if (clipTop > top) top = clipTop;
		if (clipRight < right) right = clipRight;
		if (clipBottom < bottom) bottom = clipBottom;

		pScreenX -= pDim.getX();
		pScreenY -= pDim.getY();
	}

	OwlRect r;
	r.screenX = left;
	r.screenY = top;
	r.width = std::max(0, right - left);
	r.height = std::max(0, bottom - top);
	r.offsetX = left - sx;
	r.offsetY = top - sy;
	return r;
}

//--------------------------------------------------------------------
int OwlWindow::getModalResult() const { return modalResult; }

//--------------------------------------------------------------------
bool OwlWindow::isModalRunning() const { return modalRunning; }

//--------------------------------------------------------------------
OwlDimension OwlWindow::getDimensions() const
{
    return winattr.dimension;
}

//--------------------------------------------------------------------
std::string OwlWindow::getTitle() const
{
    return winattr.title;
}

//--------------------------------------------------------------------
void OwlWindow::setTitle(const std::string title)
{
	winattr.title = title;
}

//--------------------------------------------------------------------
attr_t OwlWindow::getColor() const
{
    return winattr.color;
}

//--------------------------------------------------------------------
//--------------------------------------------------------------------
void OwlWindow::setDimensions(const OwlDimension& dim)
{
	int oldW = winattr.dimension.getWidth();
	int oldH = winattr.dimension.getHeight();
	int newW = dim.getWidth();
	int newH = dim.getHeight();

	winattr.dimension = dim;

	if (oldW != newW || oldH != newH)
	{
		if (winattr.buf != nullptr)
		{
			delete[] winattr.buf;
			winattr.buf = nullptr;
		}
		if (newW > 0 && newH > 0)
		{
			winattr.buf = new attr_t[(newH + 1) * (newW + 1)]();
		}
		onResize(oldW, oldH, newW, newH);
	}
}

//--------------------------------------------------------------------
void OwlWindow::onResize(int oldW, int oldH, int newW, int newH)
{
	int dw = newW - oldW;
	int dh = newH - oldH;

	if (dw == 0 && dh == 0)
	{
		return;
	}

	for (WL it = childList.begin(); it != childList.end(); ++it)
	{
		OwlWindow* child = *it;
		if (child == nullptr || child->getGrowMode() == gfNone)
		{
			continue;
		}

		int mode = child->getGrowMode();
		OwlDimension cDim = child->getDimensions();

		int x1 = cDim.getX();
		int y1 = cDim.getY();
		int x2 = x1 + cDim.getWidth();
		int y2 = y1 + cDim.getHeight();

		if (mode & gfGrowLoX) x1 += dw;
		if (mode & gfGrowHiX) x2 += dw;
		if (mode & gfGrowLoY) y1 += dh;
		if (mode & gfGrowHiY) y2 += dh;

		// Voorkom negatieve of 0-afmetingen bij een control
		int finalW = std::max(1, x2 - x1);
		int finalH = std::max(1, y2 - y1);

		cDim.setX(x1);
		cDim.setY(y1);
		cDim.setWidth(finalW);
		cDim.setHeigth(finalH);

		// Roept recursief ook onResize() op het child aan als dat zelf subviews heeft
		child->setDimensions(cDim);
	}
}

//--------------------------------------------------------------------
void OwlWindow::setColor(const attr_t color)
{
    winattr.color = color;
}

//--------------------------------------------------------------------
attr_t OwlWindow::getFrameColor() const
{
    return winattr.frameColor;
}

//--------------------------------------------------------------------
std::string OwlWindow::toString() const
{
	std::stringstream ss;

	ss << getTitle() << " : ";
	for (WL w = childList.begin(); w != childList.end(); ++w) {
		OwlWindow* win = (*w);
		OwlDimension dim = win->getDimensions();
		if (w != childList.begin()) {
			ss << ", ";
		}
		ss << "[title = " << win->getTitle() 
		   << ", x = " << dim.getX() 
		   << ", y = " << dim.getY() 
		   << ", h = " << dim.getHeight()
		   << ", w = " << dim.getWidth()
		   << "]";
	}
	return ss.str();
}

//--------------------------------------------------------------------
size_t OwlWindow::dataAlign() const
{
	size_t maxAlign = 1;
	for (WL it = childList.begin(); it != childList.end(); ++it)
	{
		if (*it != nullptr && (*it)->dataSize() > 0)
		{
			size_t a = (*it)->dataAlign();
			if (a > maxAlign)
			{
				maxAlign = a;
			}
		}
	}
	return maxAlign;
}

//--------------------------------------------------------------------
size_t OwlWindow::dataSize() const
{
	size_t offset = 0;
	size_t maxAlign = 1;

	for (WL it = childList.begin(); it != childList.end(); ++it)
	{
		if (*it != nullptr)
		{
			size_t sz = (*it)->dataSize();
			if (sz > 0)
			{
				size_t a = (*it)->dataAlign();
				if (a > maxAlign)
				{
					maxAlign = a;
				}
				offset = alignUp(offset, a);
				offset += sz;
			}
		}
	}
	return alignUp(offset, maxAlign);
}

//--------------------------------------------------------------------
void OwlWindow::getRecord(void* rec)
{
	if (rec == nullptr)
	{
		return;
	}

	char* base = static_cast<char*>(rec);
	size_t offset = 0;

	for (WL it = childList.begin(); it != childList.end(); ++it)
	{
		if (*it != nullptr)
		{
			size_t sz = (*it)->dataSize();
			if (sz > 0)
			{
				offset = alignUp(offset, (*it)->dataAlign());
				(*it)->getRecord(base + offset);
				offset += sz;
			}
		}
	}
}

//--------------------------------------------------------------------
void OwlWindow::setRecord(const void* rec)
{
	if (rec == nullptr)
	{
		return;
	}

	const char* base = static_cast<const char*>(rec);
	size_t offset = 0;

	for (WL it = childList.begin(); it != childList.end(); ++it)
	{
		if (*it != nullptr)
		{
			size_t sz = (*it)->dataSize();
			if (sz > 0)
			{
				offset = alignUp(offset, (*it)->dataAlign());
				(*it)->setRecord(base + offset);
				offset += sz;
			}
		}
	}
}

//--------------------------------------------------------------------
void OwlWindow::setPalette(const OwlColorPalette& pal)
{
	palette = pal;
}

//--------------------------------------------------------------------
const OwlColorPalette& OwlWindow::getPalette() const
{
	return palette;
}

//--------------------------------------------------------------------
attr_t OwlWindow::mapColor(size_t role, attr_t fallback) const
{
	const OwlWindow* current = this;
	while (current != nullptr)
	{
		if (current->palette.has(role))
		{
			return current->palette.map(role, fallback);
		}
		current = current->parent;
	}

	return fallback != 0 ? fallback : getColor();
}

//--------------------------------------------------------------------
//--------------------------------------------------------------------
bool OwlWindow::containsPoint(int px, int py) const
{
	OwlRect bounds = getClippedBounds();
	return !bounds.isEmpty()
		&& px >= bounds.screenX
		&& px < bounds.screenX + bounds.width
		&& py >= bounds.screenY
		&& py < bounds.screenY + bounds.height;
}

//--------------------------------------------------------------------
OwlWindow* OwlWindow::handleMouseClick(int px, int py)
{
	// Loop van bovenste venster (achteraan childList) naar onderste
	for (auto rit = childList.rbegin(); rit != childList.rend(); ++rit)
	{
		OwlWindow* child = *rit;
		if (child == nullptr || !child->containsPoint(px, py))
		{
			continue;
		}

		if (child->getState(sfSelectable))
		{
			child->select(); // Focus + bij sfTopLevel naar einde van childList
		}

		// Geef de klik door aan eventuele controls (knop, invoerveld) binnen child
		OwlWindow* inner = child->handleMouseClick(px, py);
		return (inner != nullptr) ? inner : child;
	}

	return nullptr;
}
