/*
 launchdialog.m - iOS lauch dialog
 Copyright (C) 2016 mittorn
 
 This program is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.
 
 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.
 */

#import <Foundation/Foundation.h>
#import <AVFoundation/AVFoundation.h>
#include <sys/stat.h>

float g_iOSVer;

int IOS_RequestAudioPerms() {
		switch ([[AVAudioSession sharedInstance] recordPermission]) {
			case AVAudioSessionRecordPermissionUndetermined:
				[[AVAudioSession sharedInstance] requestRecordPermission:^(BOOL granted){}];
			case AVAudioSessionRecordPermissionGranted:
				return true;
				break;
			case AVAudioSessionRecordPermissionDenied:
				return false;
				break;
		}
}

const char *IOS_GetDocsDir(void)
{
	if( g_iOSVer >= 8.0 )
	{
	static const char *dir = NULL;
	
	if( dir )
		return dir;
	
	NSArray *paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
	NSString *documentsDirctory = [paths objectAtIndex:0];
	[[NSFileManager defaultManager] createDirectoryAtPath:documentsDirctory withIntermediateDirectories:YES attributes:nil error:nil];
	
	dir = [documentsDirctory fileSystemRepresentation];
	NSLog(@"IOS_GetDocsDir: %s", dir);
	
	return dir;
	}
	else
	{
		static char dir[1024];
		NSArray *paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
		NSString *basePath = paths.firstObject;
		[[NSFileManager defaultManager] createDirectoryAtPath:basePath withIntermediateDirectories:YES attributes:nil error:nil];
		strcpy(dir,[basePath UTF8String]);
		mkdir(dir,777);

		NSLog(@"IOS_GetDocsDir: %s", dir);

		return dir;
	}

}
