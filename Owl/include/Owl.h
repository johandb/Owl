//-----------------------------------------------------------------------------------
// Program    : Owl.h
//
// Purpose    : Header file Owl includes
//
// Author     : Johan den Boer
//
// Created on : 13 februari 2016, 20:27
//-----------------------------------------------------------------------------------

#ifndef _OWL_H
#define	_OWL_H

#if !defined(_WIN32) && !defined(_XOPEN_SOURCE_EXTENDED)
#   define _XOPEN_SOURCE_EXTENDED 1
#endif

//--------------------------------------------------------------------
#define Uses_OwlDisplay
#define Uses_OwlDimension
#define Uses_OwlObject
#define Uses_OwlLogger
#define Uses_OwlException

#ifdef Uses_OwlConfig
#define INCLUDE_OWLCONFIG_H
#endif

#ifdef Uses_OwlApplication
#define Uses_OwlWindow
#define Uses_OwlDesktop
#define Uses_OwlEvent
#define Uses_OwlEnvironment
#define INCLUDE_OWLAPPLICATION_H
#endif

#ifdef Uses_OwlDesktop
#define INCLUDE_OWLDESKTOP_H
#endif

#ifdef Uses_OwlFrameWindow
#define Uses_OwlWindow
#define INCLUDE_OWLFRAMEWINDOW_H
#endif

#ifdef Uses_OwlWindow
#define Uses_OwlEvent 
#define INCLUDE_OWLWINDOW_H
#endif

#ifdef Uses_OwlEditor
#define Uses_OwlWindow 
#define INCLUDE_OWLEDITOR_H
#endif

#ifdef Uses_OwlBackground
#define INCLUDE_OWLBACKGROUND_H
#endif

#ifdef Uses_OwlFileDialog
#define Uses_OwlDialog
#define Uses_OwlFrameWindow
#define INCLUDE_OWLFILEDIALOG_H
#define INCLUDE_OWLDIALOG_H
#define INCLUDE_OWLFRAMEWINDOW_H
#endif

#ifdef Uses_OwlDialog
#define Uses_OwlFrameWindow
#define INCLUDE_OWLDIALOG_H
#define INCLUDE_OWLFRAMEWINDOW_H
#endif

#ifdef Uses_OwlLabel
#define Uses_OwlWindow
#define INCLUDE_OWLLABEL_H
#endif

#ifdef Uses_OwlActionLabel
#define Uses_OwlLabel
#define Uses_OwlWindow
#define INCLUDE_OWLLABEL_H
#define INCLUDE_OWLACTIONLABEL_H
#endif

#ifdef Uses_OwlButton
#define Uses_OwlWindow
#define INCLUDE_OWLBUTTON_H
#endif

#ifdef Uses_OwlList
#define Uses_OwlWindow
#define INCLUDE_OWLLIST_H
#endif

#ifdef Uses_OwlTable
#define Uses_OwlWindow
#define INCLUDE_OWLTABLE_H
#endif

#ifdef Uses_OwlStatusLine
#define INCLUDE_OWLSTATUSLINE_H
#endif

#ifdef Uses_OwlCheckBox
#define Uses_OwlWindow
#define INCLUDE_OWLCHECKBOX_H
#endif

#ifdef Uses_OwlRadioButtonGroup
#define Uses_OwlWindow
#define INCLUDE_OWLRADIOBUTTONGROUP_H
#endif

#ifdef Uses_OwlMessageBox
#define Uses_OwlFrameWindow
#define INCLUDE_OWLMESSAGEBOX_H
#define INCLUDE_OWLFRAMEWINDOW_H
#endif

#ifdef Uses_OwlInputLine
#define Uses_OwlWindow
#define INCLUDE_OWLINPUTLINE_H
#endif

#ifdef Uses_OwlLine
#define Uses_OwlWindow
#define INCLUDE_OWLLINE_H
#endif

#ifdef Uses_OwlCalendar
#define Uses_OwlWindow
#define INCLUDE_OWLCALENDAR_H
#endif

#ifdef Uses_OwlComboBox
#define Uses_OwlWindow
#define INCLUDE_OWLCOMBOBOX_H
#endif

#ifdef Uses_OwlMenubar
#define Uses_OwlWindow
#define INCLUDE_OWLMENUBAR_H
#endif

#ifdef Uses_OwlDisplay
#define Uses_OwlKey
#define INCLUDE_OWLDISPLAY_H
#endif

#ifdef Uses_OwlDimension
#define INCLUDE_OWLDIMENSION_H
#endif

#ifdef Uses_OwlObject
#define INCLUDE_OWLOBJECT_H
#endif

#ifdef Uses_OwlException
#define INCLUDE_OWLEXCEPTION_H
#endif

#ifdef Uses_OwlLogger
#define INCLUDE_OWLLOGGER_H
#endif

#ifdef Uses_OwlEnvironment
#define INCLUDE_OWLENVIRONMENT_H
#endif

#ifdef Uses_OwlKey
#define INCLUDE_OWLKEY_H
#endif

#ifdef Uses_OwlEvent
#define Uses_OwlColorPalette
#define INCLUDE_OWLWINDOW_H
#define INCLUDE_OWLEVENT_H
#endif

#ifdef Uses_OwlColorPalette
#define INCLUDE_OWLCOLORPALETTE_H
#endif

#ifdef Uses_OwlHttpClient
#define INCLUDE_OWLHTTPCLIENT_H
#endif

//--------------------------------------------------------------------
#if defined(INCLUDE_OWLOBJECT_H)
#include <OwlObject.h>
#endif

#if defined(INCLUDE_OWLHTTPCLIENT_H)
#include <OwlHttpClient.h>
#endif

#if defined(INCLUDE_OWLCONFIG_H)
#include <OwlConfig.h>
#endif

#if defined(INCLUDE_OWLEXCEPTION_H)
#include <OwlException.h>
#endif

#if defined(INCLUDE_OWLLOGGER_H)
#include <OwlLogger.h>
#endif

#if defined(INCLUDE_OWLENVIRONMENT_H)
#include <OwlEnvironment.h>
#endif

#if defined(INCLUDE_OWLDISPLAY_H)
#include <OwlDisplay.h>
#endif

#if defined(PDC_WIDE) || (!defined(_WIN32) && (defined(_XOPEN_SOURCE_EXTENDED) || defined(NCURSES_WIDECHAR)))
#   define OWL_WIDE_CURSES 1
#endif

namespace owl
{
#ifdef OWL_WIDE_CURSES
    // Enkele lijnen (Unicode Box Drawing)
    constexpr wchar_t owlSingleUL = 0x250C; // ┌
    constexpr wchar_t owlSingleUR = 0x2510; // ┐
    constexpr wchar_t owlSingleLL = 0x2514; // └
    constexpr wchar_t owlSingleLR = 0x2518; // ┘
    constexpr wchar_t owlSingleHL = 0x2500; // ─
    constexpr wchar_t owlSingleVL = 0x2502; // │

    // Dubbele lijnen (Unicode Box Drawing)
    constexpr wchar_t owlDoubleUL = 0x2554; // ╔
    constexpr wchar_t owlDoubleUR = 0x2557; // ╗
    constexpr wchar_t owlDoubleLL = 0x255A; // ╚
    constexpr wchar_t owlDoubleLR = 0x255D; // ╝
    constexpr wchar_t owlDoubleHL = 0x2550; // ═
    constexpr wchar_t owlDoubleVL = 0x2551; // ║

    // Achtergrondvulling (Unicode Block Elements)
    constexpr wchar_t owlShadeLight = 0x2591; // ░
    constexpr wchar_t owlShadeMedium = 0x2592; // ▒
    constexpr wchar_t owlShadeDark = 0x2593; // ▓

    constexpr wchar_t owlCloseBox = 0x25A0;
#else
    const attr_t owlSingleUL = bUL;
    const attr_t owlSingleUR = bUR;
    const attr_t owlSingleLL = bLL;
    const attr_t owlSingleLR = bLR;
    const attr_t owlSingleHL = bHL;
    const attr_t owlSingleVL = bVL;

    const attr_t owlDoubleUL = bUL;
    const attr_t owlDoubleUR = bUR;
    const attr_t owlDoubleLL = bLL;
    const attr_t owlDoubleLR = bLR;
    const attr_t owlDoubleHL = bHL;
    const attr_t owlDoubleVL = bVL;

    const attr_t owlShadeLight = ACS_CKBOARD;
    const attr_t owlShadeMedium = ACS_CKBOARD;
    const attr_t owlShadeDark = ACS_CKBOARD;
    const attr_t owlCloseBox = ACS_BULLET;

#endif
}

#if defined(INCLUDE_OWLDIMENSION_H)
#include <OwlDimension.h>
#endif

#if defined(INCLUDE_OWLCOLORPALETTE_H)
#include <OwlColorPalette.h>
#endif

#if defined(INCLUDE_OWLEVENT_H)
#include <OwlEvent.h>
#endif

#if defined(INCLUDE_OWLWINDOW_H)
#include <OwlWindow.h>
#endif

#if defined(INCLUDE_OWLBACKGROUND_H)
#include <OwlBackground.h>
#endif

#if defined(INCLUDE_OWLFRAMEWINDOW_H)
#include <OwlFrameWindow.h>
#endif

#if defined(INCLUDE_OWLDIALOG_H)
#include <OwlDialog.h>
#endif

#if defined(INCLUDE_OWLEDITOR_H)
#include <OwlEditor.h>
#endif

#if defined(INCLUDE_OWLFILEDIALOG_H)
#include <OwlFileDialog.h>
#endif

#if defined(INCLUDE_OWLLABEL_H)
#include <OwlLabel.h>
#endif

#if defined(INCLUDE_OWLACTIONLABEL_H)
#include <OwlActionLabel.h>
#endif

#if defined(INCLUDE_OWLCALENDAR_H)
#include <OwlCalendar.h>
#endif

#if defined(INCLUDE_OWLLIST_H)
#include <OwlList.h>
#endif

#if defined(INCLUDE_OWLTABLE_H)
#include <OwlTable.h>
#endif

#if defined(INCLUDE_OWLSTATUSLINE_H)
#include <OwlStatusLine.h>
#endif

#if defined(INCLUDE_OWLCHECKBOX_H)
#include <OwlCheckBox.h>
#endif

#if defined(INCLUDE_OWLRADIOBUTTONGROUP_H)
#include <OwlRadioButtonGroup.h>
#endif

#if defined(INCLUDE_OWLCOMBOBOX_H)
#include <OwlComboBox.h>
#endif

#if defined(INCLUDE_OWLINPUTLINE_H)
#define Uses_OwlValidator
#include <OwlValidator.h>
#include <OwlInputLine.h>
#endif

#if defined(INCLUDE_OWLLINE_H)
#include <OwlLine.h>
#endif

#if defined(INCLUDE_OWLBUTTON_H)
#include <OwlButton.h>
#endif

#if defined(INCLUDE_OWLMESSAGEBOX_H)
#include <OwlMessageBox.h>
#endif

#if defined(INCLUDE_OWLMENUBAR_H)
#include <OwlMenubar.h>
#endif

#if defined(INCLUDE_OWLKEY_H)
#include <OwlKey.h>
#endif

#if defined(INCLUDE_OWLDESKTOP_H)
#include <OwlDesktop.h>
#endif

#if defined(INCLUDE_OWLAPPLICATION_H)
#include <OwlApplication.h>
#endif

#endif	/* _OWL_H */

