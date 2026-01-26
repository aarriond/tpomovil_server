/*
 * MultiplesTimers.h
 *
 *  Created on: 17 jun. 2025
 *      Author: Gabriel
 */

#ifndef MULTIPLESTIMERS_H_
#define MULTIPLESTIMERS_H_

#include <main.h>

class MultiplesTimers {
	   list <Timer*> m_timers;
	 public:
	   MultiplesTimers();
	   MultiplesTimers & operator<<( Timer *t );
	   MultiplesTimers & operator<<( Timer &t );
	   void TmrEventosVencidos (void);
	   virtual ~MultiplesTimers();

};

#endif /* MULTIPLESTIMERS_H_ */
