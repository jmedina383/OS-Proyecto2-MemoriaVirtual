/**********************
    This file defines a physical memory frame.
    Each frame can hold one page at a time.

    @authors
	Yean G. Bobet Torres
	ID: S01539279
	Jovan Medina Canals
	ID:S01536054
***********************/

#pragma once

struct Frame {

    // Page number when ocupado is true. An occupied frame can hold -1.
    int pagina = -1;

    // True when the frame holds a page.
    bool ocupado = false;

    // Reference index of the last use of the page.
    // Only the LRU algorithm updates this value.
    int ultimoUso = -1;

};
