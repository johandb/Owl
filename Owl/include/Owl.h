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

#ifdef Uses_OwlWindow
#define Uses_OwlEvent 
#define INCLUDE_OWLWINDOW_H
#endif

#ifdef Uses_OwlBackground
#define INCLUDE_OWLBACKGROUND_H
#endif

#ifdef Uses_OwlFileDialog
#define Uses_OwlDialog
#define INCLUDE_OWLFILEDIALOG_H
#endif

#ifdef Uses_OwlDialog
#define Uses_OwlFrameWindow
#define INCLUDE_OWLDIALOG_H
#endif

#ifdef Uses_OwlFrameWindow
#define INCLUDE_OWLFRAMEWINDOW_H
#endif

#ifdef Uses_OwlLabel
#define Uses_OwlWindow
#define INCLUDE_OWLLABEL_H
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
#endif

#ifdef Uses_OwlInputLine
#define Uses_OwlWindow
#define INCLUDE_OWLINPUTLINE_H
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


//--------------------------------------------------------------------
#if defined(INCLUDE_OWLOBJECT_H)
#include <OwlObject.h>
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

#if defined(INCLUDE_OWLFILEDIALOG_H)
#include <OwlFileDialog.h>
#endif

#if defined(INCLUDE_OWLLABEL_H)
#include <OwlLabel.h>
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

#if defined(INCLUDE_OWLINPUTLINE_H)
#include <OwlInputLine.h>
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

