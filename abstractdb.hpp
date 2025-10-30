/**
 * abstractdb.hpp
 * C++ header file that should contain declaration for
 * - struct movie (given)
 * - AbstractDbTable abstract class
 * 
 * You need to modify this file to declare AbstractDbTable abstract class 
 * as specified in the hand-out (Task 1)
 */ 



#ifndef __ABSTRACT_DB_HPP__
#define __ABSTRACT_DB_HPP__

#include <string>

namespace nwen 
{
    struct movie {
        unsigned long id;
        char title[50];
        unsigned short year;
        char director[50];
    };

        
    // Abstract class for representing a database table of movies
    class AbstractDbTable {
    public:
        // returns number of movie records in the table
        virtual int rows() const = 0;

        // returns pointer to the movie at the given index
        virtual const movie* get(int index) const = 0;

        // adds movie to the table
        virtual bool add(movie& m) = 0;

        // updates the movie with the specified id
        virtual bool update(unsigned long id, movie& m) = 0;

        // removes the movie with the specified id
        virtual bool remove(unsigned long id) = 0;

        // Loads records from a CSV file
        bool loadCSV(const std::string& filename);

        // Saves records to a CSV file
        bool saveCSV(const std::string& filename);

        // Virtual destructor
        virtual ~AbstractDbTable() {}
    };
}

#endif /* __ABSTRACT_DB_HPP__ */
