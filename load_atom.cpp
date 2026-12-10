#include "fstream"
#include "iostream"
#include "atom.h"
#include "molecule.h"

void load_atom(string filename, vector<atom> &atoms)
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return;
    }
    // Process the file
    std::string line;
    while (std::getline(file, line)) {
        // Do something with each line
        if(line[0] == '#') {
            continue; // Skip comment lines
        }

        std::istringstream linestream(line);
        
        int atom_id;
        std::string atom_name,simple_name;
        double m;

        linestream >> atom_id >> atom_name >> simple_name >> m;

        atom a(atom_id, atom_name, simple_name, m);
        atoms.push_back(a);

    }

    file.close();
}

void load_molecule(string filename, vector<molecule> &molecules)
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return;
    }

    molecule m;
    std::string line;
    while (std::getline(file, line)) {

        if(line[0] == '#') continue; // Skip comment lines

        std::istringstream linestream(line);

        std::string atom_name;
        double x, y, z;
        

        linestream >> atom_name >> x >> y >> z;
    
        m.atoms.push_back(atom_name);
        m.x.push_back(x);
        m.y.push_back(y);
        m.z.push_back(z);
    }

    molecules.push_back(m);
}
