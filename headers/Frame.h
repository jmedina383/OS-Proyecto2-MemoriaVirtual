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

    // Page currently loaded in the frame.
    // -1 means that no page has been loaded.
    int pagina = -1;

    // True when the frame holds a page.
    bool ocupado = false;

    // Reference index of the last use of the page.
    // Only the LRU algorithm updates this value.
    int ultimoUso = -1;

};
