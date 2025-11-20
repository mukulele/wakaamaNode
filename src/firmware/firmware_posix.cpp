/*******************************************************************************
 * Copyright (c) 2017-2018  David Graeff <david.graeff@web.de>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 */
typedef int make_iso_compilers_happy; // if not LWIP

#include <wakaama_config.h>



#if (defined(_WIN32) || defined(__unix__))
#include <iostream>
#include <fstream>
using namespace std;

#ifdef _WIN32
#include <windows.h>

void startup(const char* lpApplicationName) {
   // additional information
   STARTUPINFO si;
   PROCESS_INFORMATION pi;

   // set the size of the structures
   ZeroMemory( &si, sizeof(si) );
   si.cb = sizeof(si);
   ZeroMemory( &pi, sizeof(pi) );

  // start the program up
  CreateProcess( lpApplicationName,   // the path
    (string(lpApplicationName)+" oldexe="+to_string(parent_pid)).c_str(),        // Command line
    NULL,           // Process handle not inheritable
    NULL,           // Thread handle not inheritable
    FALSE,          // Set handle inheritance to FALSE
    0,              // No creation flags
    NULL,           // Use parent's environment block
    NULL,           // Use parent's starting directory
    &si,            // Pointer to STARTUPINFO structure
    &pi             // Pointer to PROCESS_INFORMATION structure (removed extra parentheses)
    );
    // Close process and thread handles.
    CloseHandle( pi.hProcess );
    CloseHandle( pi.hThread );
}
#endif

#if defined(__unix__)

#include <sys/types.h>
#include <signal.h>
#include <unistd.h>
void startup(const char* lpApplicationName) {
    pid_t parent_pid;
    pid_t child_pid;
    // so the child can send a signal to the parent if needed
    parent_pid = getpid();

    child_pid = fork();
    switch( child_pid )
    {
      case -1:
         perror( "[fork-exec-test] fork failed" );
         exit( EXIT_FAILURE );
         break;

      case 0:
         // the program should receive its own command as argv[0]
         execlp( lpApplicationName, string("oldexe="+to_string(parent_pid)).c_str(), NULL );
         // should't return
         perror( "[fork-exec-test] exec failed" );
         exit( EXIT_FAILURE );
         break;

      default:
         // no errors
         break;
    }
}

#endif

#if (defined(_WIN32) || defined(__unix__))


#endif

#endif
