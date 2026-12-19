//-----------------------------------------------------------------------------------
// Program    : OwlColorPalette.h
//
// Purpose    : Interface for the OwlColorPalette class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlColorPalette) && !defined(__OwlColorPalette)
#define __OwlColorPalette

#include <vector>

namespace owl
{
    enum OwlPaletteRole
    {
        palBackground = 0,
        palBorder = 1,
        palText = 2,
        palTitle = 3,
        palHotText = 4,
        palActiveBorder = 5
    };

    class OwlColorPalette
    {
    public:
        OwlColorPalette() = default;
        OwlColorPalette(std::initializer_list<attr_t> entries)
            : colors(entries)
        {
        }

        attr_t map(size_t role, attr_t fallback = 0) const
        {
            if (role < colors.size())
            {
                return colors[role];
            }
            return fallback;
        }

        void set(size_t role, attr_t attr)
        {
            if (role >= colors.size())
            {
                colors.resize(role + 1, 0);
            }
            colors[role] = attr;
        }

        bool empty() const
        {
            return colors.empty();
        }

        bool has(size_t role) const
        {
            return role < colors.size() && colors[role] != 0;
        }

    private:
        std::vector<attr_t> colors;
    };
}

#endif
