#include <iostream>
#include <vector>
#include <string>
using namespace std;
class Auteur{
 private:
     string nom;
     bool prime;
 public:
     Auteur(string n,bool p=false):
         nom(n),prime(p){}
     string getnom() const
     {
         return nom;
     }
     bool getprime() const
     {
         return prime;
     }
     Auteur (Auteur const& ) =delete;
     Auteur& operator=(const Auteur&)=delete;
};
class Oeuvre{
 private:
     string titre;
     const Auteur &auteur;//permt de faire en sorte que la classe oeuvre ne puisse modifier l'auteur, et le "&"permet d'empecher la copie  ce sera le meme auteur qu'il s'agisse exactement de la meme chose
     string langue;
 public:
     Oeuvre(string t,const Auteur &a,string l):
         titre(t),auteur(a),langue(l){}
     string gettitre()const
     {
         return titre;
     }
     const Auteur & getauteur() const
     {
         return auteur;
     }
     string getlangue()const
     {
         return langue;
     }
     void affiche()const
     {
         cout<<titre<<",de "<<auteur.getnom()<<",en "<<langue<<".";
     }
     ~Oeuvre()
     {
         cout<<"l'oeuvre ";
         affiche();
         cout<<" n'est plus disponnible."<<endl;
     }
     Oeuvre(Oeuvre const &)=delete;
     Oeuvre& operator=(const Oeuvre&)=delete ;
};
class Exemplaire {
 private:
     Oeuvre & oeuvre;
 public:
     Exemplaire(const Oeuvre &o):
         Oeuvre(o)
         {
             cout<<"Nouvel exemplaire de: ";
             oeuvre.affiche();
             cout<<endl;
         }
     Exemplaire (const Exemplaire & e):
         oeuvre(e.oeuvre){
            cout <<"Copie d'un nouvel exemplaire de:";
            oeuvre.affiche();
            cout<<endl;
         }
    ~Exemplaire (){
       cout<<"un exemplaire de ";
       oeuvre.affiche();
       cout<<" a ete jete!"<<endl;
    }
    const Oeuvre & getoeuvre() const
    {
        return oeuvre;
    }
    void affiche(){
       cout<<"Exemplaire de :";
       oeuvre.affiche;
    }
};
class Bibliotheque {
 private:
    string nom;
    vector <Exemplaire*> exemplaires;
 public:
     Bibliotheque(string n):
         nom(n)
         {
             cout<<"la Bibliotheque "<<nom<<" est ouverte!"<<endl;
         }
     string getnom()const
     {
         return nom;
     }
     void stocker(const Oeuvre & o,int n=1)
     {
         for(int i=0;i<n;i++){
            exemplaires.pushback(newExemplaire(o));//permet de creer un objet qui sera ici un pointeur
         }
     }
     void lister_exemplaire(string l="")const {
         int n=0;
         for(int i=0;i<exemplaires.size();i++){
            if(&exemplaires[i].getoeuvre().getlangue())
                n++;
         }
     }
};
int main()
{
  Auteur a1("Victor Hugo"),
         a2("Alexandre Dumas"),
         a3("Raymond Queneau", true);

  Oeuvre o1("Les Misérables"           , a1, "français" ),
         o2("L'Homme qui rit"          , a1, "français" ),
         o3("Le Comte de Monte-Cristo" , a2, "français" ),
         o4("Zazie dans le métro"      , a3, "français" ),
         o5("The Count of Monte-Cristo", a2, "anglais" );

  Bibliotheque biblio("municipale");
  biblio.stocker(o1, 2);
  biblio.stocker(o2);
  biblio.stocker(o3, 3);
  biblio.stocker(o4);
  biblio.stocker(o5);

  cout << "La bibliothèque " << biblio.getNom()
       << " offre les exemplaires suivants :" << endl;
  biblio.lister_exemplaires();

  const string langue("anglais");
  cout << " Les exemplaires en "<< langue << " sont :" << endl;
  biblio.lister_exemplaires(langue);

  cout << " Les auteurs à succès sont :" << endl;
  biblio.afficher_auteurs(true);

  cout << " Il y a " << biblio.compter_exemplaires(o3) << " exemplaires de "
       << o3.getTitre() << endl;

  return 0;
}
