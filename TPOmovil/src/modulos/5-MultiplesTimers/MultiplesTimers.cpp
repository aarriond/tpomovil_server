/*
 * MultiplesTimers.cpp
 *
 *  Created on: 17 jun. 2025
 *      Author: Gabriel
 */

#include <main.h>

MultiplesTimers::MultiplesTimers() {
	// TODO Auto-generated constructor stub

}

 void MultiplesTimers::TmrEventosVencidos (void){
	 for(auto q : m_timers)
		 q->TmrEvent();
}

MultiplesTimers& MultiplesTimers::operator<<(Timer *t) {
	m_timers.push_back(t);
	return *this;
}

MultiplesTimers& MultiplesTimers::operator<< (Timer &t) {
	m_timers.push_back(&t);
	return *this;
}



MultiplesTimers::~MultiplesTimers() {
	// TODO Auto-generated destructor stub
}

