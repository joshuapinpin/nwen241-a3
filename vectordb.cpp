/**
 * vectordb.cpp
 * C++ source file that should contain implementation for member functions
 * - rows()
 * - get()
 * - add()
 * - update()
 * - remove()
 * 
 * You need to modify this file to implement the above-mentioned member functions
 * as specified in the hand-out (Task 3)
 */ 

#include "vectordb.hpp"

namespace nwen{

	/**
	 * Returns the number of rows (the size) of the table
	 */
	int VectorDbTable::rows() const{
	    return table.size();
	}

	/**
	 * Gets and returns the movie at the specified index
	 * Returns null if invalid index
	 */
	const movie* VectorDbTable::get(int index) const{
	    if(index < 0 || index >= (int)table.size()) return nullptr;
	    else return &table[index];
	}

	/**
	 * Adds a movie to the table
	 */
	bool VectorDbTable::add(movie& m){
	    bool exists = false;
	    for(auto it = table.begin(); it != table.end(); ++it){
	    	if(it->id == m.id) exists = true;
	    }

	    // Returns false if a record with same id exists
	    if(exists) return false;

	    // adds move to table
	    table.push_back(m);
	    return true;
	}

	/**
	 * Updates a record in the table with the specified id
	 */
	bool VectorDbTable::update(unsigned long id, movie& m){

		// Check through the table if movie exists
		for(auto it = table.begin(); it != table.end(); ++it){
			// updates movie record if found
			if(it->id == id){*it = m; return true;}
		}
	    return false;
	}

	/**
	 * Removes a record from the table with the specified id
	 */
	bool VectorDbTable::remove(unsigned long id){
		// Check through the table if movie exists
	    for(auto it = table.begin(); it != table.end(); ++it){
	    	// Removes movie from table if found.
	        if(it->id == id){table.erase(it); return true;}
	    }
	    return false;
	}
}
