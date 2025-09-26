#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <limits>
#include <sstream>
#include <iomanip>
using namespace std;

string FormatearInt(int numero){
    string numString = to_string(numero);
    if (numString.size()<3){
        if (numString.size()<2){
            numString="00"+numString;
        }else{
            numString="0"+numString;
        }
    }
    return numString;
}


class Ganador
{
public:
    const string &getFecha() const {
        return fecha;
    }
    void setFecha(const string &fecha) {
        Ganador::fecha = fecha;
    }
    const string &getNumero() const {
        return numero;
    }
    void setNumero(const string &numero) {
        Ganador::numero = numero;
    }
    Ganador(string fecha, string numero):fecha(fecha),numero(numero){};
    Ganador():fecha(""),numero(""){};
private:
    string fecha;
    string numero;

};

class Probabilidad
{
public:

    Probabilidad(int Apariciones, string numero):Apariciones(Apariciones),numero(numero){};
    Probabilidad():Apariciones(0),numero(""){}

    int getApariciones() const {
        return Apariciones;
    }

    void setApariciones(int apariciones) {
        Apariciones = apariciones;
    }

    const string &getNumero() const {
        return numero;
    }

    void setNumero(const string &numero) {
        Probabilidad::numero = numero;
    }

    double getTransicion() const {
        return transicion;
    }

    void setTransicion(double transicion) {
        Probabilidad::transicion = transicion;
    }

private:
    int Apariciones;
    string numero;
    double transicion;

};

vector<double> CalcularP(vector<vector<Probabilidad>> traspuesta, vector<double> Panterior, int dias){
    vector<double> newP;
    for (int i = 0; i < traspuesta.size(); ++i) {
        double resultado=0;
        for (int j = 0; j < traspuesta[i].size(); ++j) {
            for (int k = 0; k < 999; ++k) {
                if (traspuesta[i][j].getNumero()== to_string(k)){
                    resultado=resultado+traspuesta[i][j].getTransicion()*Panterior[k];
                    if (resultado>0){
                        int jiijijkja=3;
                    }
                    break;
                }
            }
        }
        newP.push_back(resultado);
    }
    dias--;
    if (dias>0){
        return CalcularP(traspuesta,newP,dias-1);
    } else{
     return newP;
    }
}

void MatrizGenerador(vector<vector<Probabilidad>> &MatrizEstocastica, vector<Ganador>data){
    int j=0;
    bool existe=0;
    int k=0;
    while (k<1000){
        vector<Probabilidad> pos;
        string numString = FormatearInt(k);
        for (int i = 0; i < data.size(); ++i) {
            existe=0;
            if (data[i].getNumero()==numString && i>0){
                for (int l = 0; l < pos.size(); ++l) {
                    if (pos[l].getNumero()==data[i-1].getNumero()){
                        existe=1;
                        pos[l].setApariciones(pos[l].getApariciones()+1);
                    }
                }
                if (existe!=1){
                    Probabilidad n;
                    n.setNumero(data[i-1].getNumero());
                    n.setApariciones(n.getApariciones()+1);
                    pos.push_back(n);
                }
            }
        }
        int acumuladas=0;
        for (int i = 0; i < pos.size(); ++i) {
            if (pos[i].getApariciones()>1){
                acumuladas = acumuladas + (pos[i].getApariciones()-1);
            }
        }
        for (int i = 0; i < pos.size(); ++i) {
            double numerador = pos[i].getApariciones();
            double denominador = pos.size()+acumuladas;
            double transicion = numerador/denominador;
            pos[i].setTransicion(transicion);
        }
        MatrizEstocastica.push_back(pos);
        k++;
    }
    /*for (int i = 0; i < MatrizEstocastica.size(); ++i) {
        cout<<i<<": ";
        for (int l = 0; l < MatrizEstocastica[i].size(); ++l) {
            cout<<"("<<MatrizEstocastica[i][l].getNumero()<<"\t"<<MatrizEstocastica[i][l].getTransicion()<<")\t";
        }
        cout<<endl;
    }*/
}

void TraspuestaGenerador(vector<vector<Probabilidad>> &Traspuesta, vector<vector<Probabilidad>> MatrizEstocastica){
    int i=0;
    int h=0;
    string newString;
    while (h<1000){
        vector<Probabilidad> fila;
        newString = FormatearInt(h);
        for (int l = 0; l < MatrizEstocastica.size(); ++l) {
            Probabilidad m;
            i=0;
            for (int n = 0; n < MatrizEstocastica[l].size(); ++n) {
                if (MatrizEstocastica[l][i].getNumero() == newString){
                    m.setNumero(FormatearInt(l));
                    m.setApariciones(m.getApariciones()+MatrizEstocastica[l][i].getApariciones());
                    m.setTransicion(MatrizEstocastica[l][i].getTransicion());
                    fila.push_back(m);
                    break;
                } else{
                    i++;
                }
            }
        }
        Traspuesta.push_back(fila);
        h++;
    }
}

void PinicialGenerador(vector<Ganador> data, vector<double> &p0){
    string ultimo = data[0].getNumero();
    double numerofinal = stod(ultimo);
    for (int l = 0; l < 999; ++l) {
        if (numerofinal == l){
            p0.push_back(1);
        } else{
            p0.push_back(0);
        }
    }
}

int ExtraerDatos(vector<Ganador> &data){
    ifstream file("C:\\Users\\SSD Core i7 10GB\\CLionProjects\\untitled27\\PICK_3.csv");
    if (!file.is_open()) {
        cout << "No se pudo abrir el archivo " << endl;
        return 1;
    }
    string line;

    while (getline(file, line)) {

        stringstream ss(line);
        string field;
        int i=0;
        Ganador n1;

        while (getline(ss, field, ',')) {
            if (i==0) {
                n1.setFecha(field);
            } else{
                if (field.size()<3){
                    field="0"+field;
                }
                n1.setNumero(field);
            }
            i++;
        }
        data.push_back(n1);
    }
    file.close();
    return 0;
}

void agregarNuevosResultados(string resultado){
    string nuevaFecha;
    string filename = "C:\\Users\\SSD Core i7 10GB\\CLionProjects\\untitled27\\PICK_3.csv";
    ifstream input_file(filename);
    if (!input_file.is_open()) {
        cout << "No se pudo abrir el archivo para lectura" << endl;
    }
    vector<string> lines;
    string line;
    while (getline(input_file, line)) {
        lines.push_back(line);
    }
    input_file.close();

    ofstream output_file(filename);
    if (!output_file.is_open()) {
        cout << "No se pudo abrir el archivo para escritura" << endl;
    }

    string LastFecha=lines[0];
    size_t posicion_coma = LastFecha.find(',');
    string fecha = LastFecha.substr(0, posicion_coma);

    size_t posmes = LastFecha.find('/');
    string mes = LastFecha.substr(0, 2);

    size_t posdia = LastFecha.find('/', posmes+1);
    string dia = LastFecha.substr(posmes+1, 2);

    string anio = LastFecha.substr(posdia+1, 4);

    string diaMas;
    string mesMas;

    if ((stoi(dia)+1)<10){
        diaMas = "0"+to_string(stoi(dia)+1);
    } else{
        diaMas = to_string(stoi(dia)+1);
    }

    if ((stoi(mes)+1)<10){
        mesMas = "0"+to_string(stoi(mes)+1);
    } else{
        mesMas = to_string(stoi(mes)+1);
    }


    if ((mes=="12")&&(dia=="31")){
        nuevaFecha="01/01/"+ to_string(stoi(anio)+1);
    }else if ((mes == "04")||(mes == "06")||(mes == "09")||(mes == "11")){
        if (dia<"30"){
            nuevaFecha=mes+"/"+diaMas +"/"+anio;
        } else{
            nuevaFecha=mesMas+"/01/"+anio;
        }
    }else if ((mes == "02")){
        int bisiesto = stoi(anio);
        if ((bisiesto/4 == 0) && (bisiesto/100 != 0 || bisiesto / 400 == 0)) {
            if (dia<"29"){
                nuevaFecha=mes+"/"+diaMas +"/"+anio;
            } else{
                nuevaFecha=mesMas+"/01/"+anio;
            }
        } else {
            if (dia<"28"){
                nuevaFecha=mes+"/"+diaMas+"/"+anio;
            } else{
                nuevaFecha=mesMas+"/01/"+anio;
            }
        }
    }else{
        if (dia<"31"){
            nuevaFecha=mes+"/"+diaMas +"/"+anio;
        } else{
            nuevaFecha=mesMas+"/01/"+anio;
        }
    }

    output_file << nuevaFecha+","+resultado<< endl;

    for (const string& old_line : lines) {
            output_file << old_line << endl;
    }

    output_file.close();
}

int main() {
    vector<Ganador> data;
    int error = ExtraerDatos(data);
    if (error !=0){
        return 1;
    }

    vector<vector<Probabilidad>> MatrizEstocastica;
    MatrizGenerador(MatrizEstocastica,data);

    vector<vector<Probabilidad>> Traspuesta;
    TraspuestaGenerador(Traspuesta,MatrizEstocastica);

    vector<double> p0;
    PinicialGenerador(data,p0);



    int decision=0;
    int fin1=0;
    int fin2=0;
    while (decision !=5){
        cout<<"\n<<<<<Bienvenido al programa predictivo de loteria, por favor elija una opcion>>>>>\n\n";
        cout<<"1.Agregar un nuevo resultado\n2.Consultar posicion de matriz estocastica\n3.Ganador mas probable dentro de cierta cantidad de dias\n4.Probabilidad de algun numero dentro de cierta cantidad de dias\n5.Volver\n";

        if (!(cin>>decision)){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            system("cls");
            continue;
        }
        system("cls");
        if ((decision != 1)&&(decision != 2)&&(decision != 3)&&(decision != 4)){
            continue;
        }
        if (decision==1){
            int NuevoNumero;
            string NumeroFormateado;
            while (fin1!=-1){
                NuevoNumero=0;
                system("cls");
                cout<<"Por favor digite el numero ganador del dia mas reciente (0-999)\n";
                if (!(cin>>NuevoNumero)){
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    system("cls");
                    continue;
                }
                if (NuevoNumero>=0 && NuevoNumero<=999){
                    NumeroFormateado= FormatearInt(NuevoNumero);
                    fin1=-1;
                }
            }
            agregarNuevosResultados(NumeroFormateado);
            cout<<"Se ha agregado el resultado\n";
            system("PAUSE");
        }
        if (decision==2){
            int coord1=0;
            int coord2=0;
            fin2 = 0;
            double prob =0;
            while (fin2 != -1){
                system("cls");
                cout<<"\nDigite la posicion que desea consultar en el formato (i,j):\ni=";
                if (!(cin>>coord1)){
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    system("cls");
                    continue;
                }
                if (coord1>=0 && coord1<=999){
                    system("cls");
                    cout<<"j=";
                    if (!(cin>>coord2)){
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        system("cls");
                        continue;
                    }
                    if (coord2>=0 && coord2<=999){
                        vector<Probabilidad> fila = MatrizEstocastica[coord1];
                        for (int i = 0; i < MatrizEstocastica[coord1].size(); ++i) {
                            if (MatrizEstocastica[coord1][i].getNumero()== FormatearInt(coord2)){
                                prob = MatrizEstocastica[coord1][i].getTransicion();
                            }
                        }
                        cout<<"La posicion de la matriz estocastica ("<<coord1<<","<<coord2<<") es "<<prob<<"\n";
                        system("PAUSE");
                        system("cls");
                        fin2=-1;
                    }
                }
            }

        }
        if (decision==3){
            double dias =0;
            int fin3=0;
            system("cls");
            while (fin3!=-1){
                cout<<"Digite el numero de dias que quiere predecir: \n";
                if (!(cin>>dias)){
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    system("cls");
                    continue;
                }else{
                    fin3=-1;
                }
            }
            vector<double> newP =CalcularP(Traspuesta,p0,dias);
            vector<int> mayores;
            double probmayor=0;
            for (int i = 0; i < newP.size(); ++i) {
                if (newP[i]>probmayor){
                    probmayor=newP[i];
                    mayores.clear();
                    mayores.push_back(i);
                }else{
                    if (newP[i]==probmayor){
                        mayores.push_back(i);
                    }
                }
            }
            stringstream ss;
            ss << fixed << setprecision(15) << probmayor;
            string resultado = ss.str();
            if (mayores.size()==1){

                cout<<"Despues de "<<dias<<" dias, el numero ganador mas probable es "<<mayores[0]<<" con una probabilidad de "+resultado+"\n";
            }else{
                cout<<"Despues de "<<dias<<" dias con una probabilidad de "+resultado<<" los numeros mas probables son:\n";
                for (int i = 0; i < mayores.size(); ++i) {
                    cout<<mayores[i]<<"\n";
                }
            }

            system("PAUSE");
            system("cls");
        }
        if (decision ==4){
            double dias =0;
            int numeroDeseado=0;
            int fin3=0;
            system("cls");
            while (fin3!=-1){
                cout<<"Digite el numero de dias que quiere predecir: \n";
                if (!(cin>>dias)){
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    system("cls");
                    continue;
                }else{
                    fin3=-1;
                }
            }
            fin3=0;
            while (fin3!=-1){
                cout<<"Digite el numero del cual desea hallar la probabilidad: \n";
                if (!(cin>>numeroDeseado)){
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    system("cls");
                    continue;
                }
                if (numeroDeseado>=0 && numeroDeseado<=999){
                    fin3=-1;
                }
            }
            vector<double> newP =CalcularP(Traspuesta,p0,dias);
            stringstream ss2;
            ss2 << fixed << setprecision(15) << newP[numeroDeseado];
            string resultado = ss2.str();
            cout<<"La probabilidad de que el numero "<<numeroDeseado<<" sea el ganador despues de "<<dias<<" dias es de "<<resultado<<"\n";
            system("PAUSE");
            system("cls");
        }
    }


    return 0;


}

