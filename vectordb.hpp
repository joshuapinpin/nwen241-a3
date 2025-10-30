/**
 * vectordb.hpp
 * C++ header file that should contain declaration for
 * - VectorDbTable class
 * 
 * You need to modify this file to declare VectorDbTable class 
 * as specified in the hand-out (Task 2)
 */ 

#include <vector>
#include <string>
#include "abstractdb.hpp"

namespace nwen{
    class VectorDbTable : public AbstractDbTable{
    private:
        std::vector<movie> table;
    public:
        // Default constructor
        VectorDbTable(){}

        // returns number of movie records in the table
        int rows() const override;

        // returns pointer to the movie at given index
        const movie* get(int index) const override;

        // adds movie to the table
        bool add(movie& m) override;

        // updates movie with specified id
        bool update(unsigned long id, movie& m) override;

        // removes movie with specified id
        bool remove(unsigned long id) override;
    };
}