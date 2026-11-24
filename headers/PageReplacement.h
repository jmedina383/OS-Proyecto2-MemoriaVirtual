/**********************
    This file declares the page replacement algorithms.

    Each algorithm receives the reference string and the
    number of frames, simulates every reference, and prints
    a horizontal table with the state of the frames and
    the total number of page faults.

    @authors
	Yean G. Bobet Torres
	ID: S01539279
	Jovan Medina Canals
	ID:S01536054
***********************/

#pragma once

#include "DLList.h"

// simularFIFO(): replaces the page that has been in memory
// the longest (First In, First Out).
void simularFIFO(const DLList<int>& referencias, int cantidadFrames);

// simularOptimo(): replaces the page that will not be used
// for the longest time in the future.
void simularOptimo(const DLList<int>& referencias, int cantidadFrames);

// simularLRU(): replaces the page that has not been used
// for the longest time (Least Recently Used).
void simularLRU(const DLList<int>& referencias, int cantidadFrames);
