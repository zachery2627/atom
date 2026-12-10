#include "atom.h"
#include "molecule.h"
#include "algorithm"
#include "Vec3.h"


double find_m_by_name(vector<atom> &atoms, string name)
{
    for(auto &a : atoms)
    {
        if(a.atom_name == name)
        {
            return a.m;
        }
    }
    return 0;
}
 

Vec3 calculate_cetre_of_mass(vector<atom> &atoms, molecule &molecule)
{
    double M=0;
    for(auto &atom_name : molecule.atoms)
    {
        M += find_m_by_name(atoms, atom_name);

    }

    double X=0, Y=0, Z=0;
    
    Vec3 c;

    for(int i=0; i<molecule.atoms.size(); i++)
    {
        double m = find_m_by_name(atoms, molecule.atoms[i]);
        X += m * molecule.x[i];
        Y += m * molecule.y[i];
        Z += m * molecule.z[i];

        // c = c + molecule.location[i] * m;
    }

    return Vec3(X/M, Y/M, Z/M);
}
double distance(Vec3 a, Vec3 b)
{
    return sqrt((a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y) + (a.z-b.z)*(a.z-b.z));
}

double calcute_Rg(vector<atom> &atoms, molecule &molecule, Vec3 c)
{
    double M=0;
    for(auto &atom_name : molecule.atoms)
    {
        M += find_m_by_name(atoms, atom_name);
    }

    double Rg2=0;
    for(int i=0; i<molecule.atoms.size(); i++)
    {
        double m = find_m_by_name(atoms, molecule.atoms[i]);
        double tmp = (molecule.x[i]-c.x)*(molecule.x[i]-c.x) + (molecule.y[i]-c.y)*(molecule.y[i]-c.y) + (molecule.z[i]-c.z)*(molecule.z[i]-c.z);
        Rg2 += m * tmp;
    }
    Rg2/=M;
    return sqrt(Rg2);
}

double find_max(vector<double> values){

    double a = values[0];
    for(int i=1; i<values.size(); i++)
    {
        if(values[i] > a)
        {
            a = values[i];
        }
    }
    return a;
}

double find_min(vector<double> values){

    double a = values[0];
    for(int i=1; i<values.size(); i++)
    {
        if(values[i] < a)
        {
            a = values[i];
        }
    }
    return a;

}

void find_Bouding_box(molecule &molecule){
    
    double x_max = find_max(molecule.x);
    double x_min = find_min(molecule.x);

    double y_max = find_max(molecule.y);
    double y_min = find_min(molecule.y);

    double z_max = find_max(molecule.z);
    double z_min = find_min(molecule.z);

    Vec3 p_min(x_min, y_min, z_min);
    Vec3 p_max(x_max, y_max, z_max);

    Vec3 L = p_max - p_min;
}

void calculate_P_distance(molecule &molecule)
{
    double d_avg = 0, K=0, fc=0;

    for(int i=0; i<molecule.atoms.size(); i++)
    {
        for(int j=0;j<i;j++){
            K++;
            d_avg += distance(molecule.location[i], molecule.location[j]);
        }
    }
    d_avg /= K;

    for(int i=0; i<molecule.atoms.size(); i++)
    {
        for(int j=0;j<i;j++){
            fc += distance(molecule.location[i], molecule.location[j])-d_avg;
        }
    }
    fc/= K;
}
