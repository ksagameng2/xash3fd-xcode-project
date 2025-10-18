/*
game.cpp -- executable to run Xash Engine
Copyright (C) 2011 Uncle Mike

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
*/

#include "port.h"
#include "build.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <SDL2/SDL.h>

#include <dlfcn.h>
#define XASHLIB "@executable_path/xash.dylib"
#define FreeLibrary( x ) dlclose( x )


#define XASH_SDL

#ifndef XASH_GAMEDIR
#define XASH_GAMEDIR "valve" // !!! Replace with your default (base) game directory !!!
#endif

typedef void (*pfnChangeGame)( const char *progname );
typedef int  (*pfnInit)( int argc, char **argv, const char *progname, int bChangeGame, pfnChangeGame func );
typedef void (*pfnShutdown)( void );

static pfnInit     Host_Main;
static pfnShutdown Host_Shutdown = NULL;
static char        szGameDir[128]; // safe place to keep gamedir
static int         szArgc;
static char        **szArgv;
static HINSTANCE   hEngine;

static void Launch_Error( const char *szFmt, ... )
{
	static char	buffer[16384];	// must support > 1k messages
	va_list		args;

	va_start( args, szFmt );
	vsnprintf( buffer, sizeof(buffer), szFmt, args );
	va_end( args );

	fprintf( stderr, "Xash Error: %s\n", buffer );

	exit( 1 );
}

static void Sys_LoadEngine( void )
{
	hEngine = dlopen( XASHLIB, RTLD_NOW );
	if( !hEngine )
	{
		Launch_Error( "Unable to load %s: %s", XASHLIB, dlerror( ));
		return;
	}

	Host_Main = (pfnInit)dlsym( hEngine, "Host_Main" );

	if( !Host_Main )
	{
		Launch_Error( "%s missed 'Host_Main' export: %s", XASHLIB, dlerror( ));
		return;
	}

	Host_Shutdown = (pfnShutdown)dlsym( hEngine, "Host_Shutdown" );
}

static void Sys_UnloadEngine( void )
{
	if( Host_Shutdown ) Host_Shutdown( );
	if( hEngine ) FreeLibrary( hEngine );

	hEngine = NULL;
	Host_Main = NULL;
	Host_Shutdown = NULL;
}

static void Sys_ChangeGame( const char *progname )
{
	// a1ba: may never be called within engine
	// if platform supports execv() function
	if( !progname || !progname[0] )
	{
		Launch_Error( "Sys_ChangeGame: NULL gamedir" );
		return;
	}

	if( Host_Shutdown == NULL )
	{
		Launch_Error( "Sys_ChangeGame: missed 'Host_Shutdown' export\n" );
		return;
	}

	strncpy( szGameDir, progname, sizeof( szGameDir ) - 1 );

	Sys_UnloadEngine();
	Sys_LoadEngine ();
	Host_Main( szArgc, szArgv, szGameDir, 1, Sys_ChangeGame );
}

static int Sys_Start( void )
{
	int ret;
	pfnChangeGame changeGame = NULL;

	const char *IOS_GetDocsDir(void);
	setenv("XASH3D_RODIR", SDL_GetBasePath(), true);
	
	strncpy( szGameDir, XASH_GAMEDIR, sizeof( szGameDir ) - 1 );

	Sys_LoadEngine();

	if( Host_Shutdown )
		changeGame = Sys_ChangeGame;

	ret = Host_Main( szArgc, szArgv, szGameDir, 0, 0 ? NULL : changeGame );

	Sys_UnloadEngine();

	return ret;
}

int main( int argc, char **argv )
{
	szArgc = argc;
	szArgv = argv;
	
	int IOS_RequestAudioPerms(void);
	IOS_RequestAudioPerms();
	
	return Sys_Start();
}
