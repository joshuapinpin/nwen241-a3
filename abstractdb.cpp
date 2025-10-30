/**
 * abstractdb.cpp
 * C++ source file that should contain implementation for member functions
 * - loadCSV()
 * - saveCSV()
 * 
 * You need to modify this file to implement the above-mentioned member functions
 * as specified in the hand-out (Tasks 4 and 5)
 */ 

#include "abstractdb.hpp"
#include <fstream>
#include <iostream>
// For challenge
#include <sstream>
#include <regex>
#include <cstring>

using namespace std;

namespace nwen{
	/**
	 * Saves all movie records into a CSV file
	 */
	bool AbstractDbTable::saveCSV(const string& filename){
		// File stream output object
		ofstream fsOut;
		fsOut.open(filename, ios::trunc); // trunc empties file before writing.

		// Check if have opened file
		if(!fsOut.is_open()) return false;

		// Write records to file
		for(int i = 0; i < rows(); ++i){

			// Current movie
			const movie* m = get(i);

			// Check if it's a valid movie
			if(m == nullptr){fsOut.close(); return false;}

			// Write to stream
			fsOut 
				<< m->id << "," // ID
				<< "\"" << m->title<<"\"," // Title
				<< m->year << ","// Year
				<< "\"" << m-> director << "\"\n";// Director

			// check if out is good
			if(!fsOut.good()){fsOut.close(); return false;}
		}

		// Saving Successful
		fsOut.close();
		return true;
	}


	/** CHALLENGE **/

	/**
	 * Process the ID
	 * Check the validity of the ID by checking it's a digit
	 */
	bool processID(istringstream& ssLine, string& id, movie& m){
		if(!getline(ssLine, id, ',')) return false;
		// make sure every element is a digit
		for(char c : id) if(!isdigit(c)) return false; 
		m.id = stoul(id);
		return true;
	}

	/**
	 * Process the Title
	 * Remove any quotation marks before storing the field
	 */
	bool processTitle(istringstream& ssLine, string& title, movie& m){
		if(!getline(ssLine, title, ',')) return false;

		// Check if the start and end is a quote
		if(title.front() == '"') title.erase(0,1);
		if(title.back() == '"') title.erase(title.size()-1,1);

		// Check if valid string
		if(title.size() == 0) return false;

		// Copying title to the movie's title field
		strncpy(m.title, title.c_str(), sizeof(m.title));
        m.title[sizeof(m.title) - 1] = '\0';
		return true;
	}

	/**
	 * Process the year
	 * Check the validity of the year by checking it's a digit
	 */
	bool processYear(istringstream& ssLine, string& year, movie& m){
		if (!getline(ssLine, year, ',')) return false;

		// make sure every element is a digit
        for (char c : year) if (!isdigit(c)) return false;

        // set year, must cast to short
        m.year = static_cast<unsigned short>(std::stoi(year));
    	return true;
	}

	/**
	 * Process the Director
	 * Remove any quotation marks before storing the field
	 */
	bool processDirector(istringstream& ssLine, string& director, movie& m){
		if(!getline(ssLine, director)) return false;

		// Check if start and end is a quote
		if(director.front() == '"') director.erase(0,1);
		if(director.back() == '"') director.erase(director.size()-1,1);

		// check if valid string
		if(director.size() == 0) return false;

		// Copy director to movie's field
		strncpy(m.director, director.c_str(), sizeof(m.director));
        m.director[sizeof(m.director) - 1] = '\0';
		return true;
	}

	/**
	 * Loads the records saved in a CSV file
	 * Adds all movie records to the table.
	 */
	bool AbstractDbTable::loadCSV(const string& filename){
		// File stream input object
		ifstream fsIn;
		fsIn.open(filename);

		// Check if have opened file
		if(!fsIn.is_open()) return false;

		// Read Lines and Parse Records
		string line;
		
		while(getline(fsIn, line)){
			// String Stream and variables
			istringstream ssLine(line);
			string id, title, year, director;
			movie cur_movie;

			// Process and validate the movie fields
			if(processID(ssLine, id, cur_movie) 
					&& processTitle(ssLine, title, cur_movie)
					&& processYear(ssLine, year, cur_movie) 
					&& processDirector(ssLine, director, cur_movie)){

				// Check if adding was successful
				if(!add(cur_movie)) return false;
			}
			// If one of the record elements failed.
			else return false;
		}

		// Loading Successful.
		fsIn.close();
		return true;
	}
}
