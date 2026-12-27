#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <cmath>
using namespace std;
enum SursaEnergie { solar = 0, eoliana = 1, hidro = 2, biomasa = 3 };
const char* numeSursa(SursaEnergie s)
{
	switch (s) {
	case solar: return "solara";
	case eoliana: return "eoliana";
	case hidro: return "hidro";
	case biomasa: return "biomasa";
	}
	return "necunoscuta";
}
class Facturabil {
public:
	virtual double valoareFactura() const = 0;
	virtual ~Facturabil() {}

};

class ContractEnergie : public Facturabil
{
private:
	const int nrContract;
	static int contor;
	char* numeClient;
	SursaEnergie sursa;
	int durata;
	double* consumEstimat;
	double* consumEfectiv;
	float pretKWh;
public:
	//constr fara param 
public:
	ContractEnergie() :nrContract(contor++)
	{
		this->numeClient = new char[strlen("n/a") + 1];
		strcpy(this->numeClient, "n/a");
		this->sursa = solar;
		this->durata = 0;
		this->consumEfectiv = nullptr;
		this->consumEstimat = nullptr;
		this->pretKWh = 0;
	}
	//constr cu param
	ContractEnergie(const char* numeClient, SursaEnergie sursa, int durata, double* consumEstimat, double* consumEfectiv, float pretKWh) :nrContract(contor++)
	{
		if (numeClient != nullptr)
		{
			this->numeClient = new char[strlen(numeClient) + 1];
			strcpy(this->numeClient, numeClient);
		}
		else {
			this->numeClient = new char[strlen("n/a") + 1];
			strcpy(this->numeClient, "n/a");
		}
		this->sursa = sursa;

		if (durata > 0) {
			this->durata = durata;
			this->consumEstimat = new double[durata];
			this->consumEfectiv = new double[durata];
			for (int i = 0; i < durata; i++) {
				if (consumEstimat != nullptr)
					this->consumEstimat[i] = consumEstimat[i];

				else {
					this->consumEstimat[i] = 0;
				}
				if (consumEfectiv != nullptr)
					this->consumEfectiv[i] = consumEfectiv[i];
				else
					this->consumEfectiv[i] = 0;

			}

		}
		else {
			this->durata = 0;
			this->consumEfectiv = nullptr;
			this->consumEstimat = nullptr;


		}
		if (pretKWh > 0)
		{
			this->pretKWh = pretKWh;
		}
		else {
			this->pretKWh = 0;
		}
	}
	//constr de copiere
	ContractEnergie(const ContractEnergie& c) :nrContract(contor++)
	{
		if (c.numeClient != nullptr)
		{
			this->numeClient = new char[strlen(c.numeClient) + 1];
			strcpy(this->numeClient, c.numeClient);
		}
		else {
			this->numeClient = new char[strlen("n/a") + 1];
			strcpy(this->numeClient, "n/a");
		}
		this->sursa = c.sursa;

		if (c.durata > 0) {
			this->durata = c.durata;
			this->consumEstimat = new double[c.durata];
			this->consumEfectiv = new double[c.durata];
			for (int i = 0; i < c.durata; i++) {
				if (c.consumEstimat != nullptr)
					this->consumEstimat[i] = c.consumEstimat[i];

				else {
					this->consumEstimat[i] = 0;
				}
				if (c.consumEfectiv != nullptr)
					this->consumEfectiv[i] = c.consumEfectiv[i];
				else
					this->consumEfectiv[i] = 0;

			}
		}
		else {
			this->durata = 0;
			this->consumEstimat = nullptr;
			this->consumEfectiv = nullptr;
		}
		this->pretKWh = c.pretKWh;


	}
	//destr 
	~ContractEnergie()
	{
		delete[]this->numeClient;
		delete[]this->consumEfectiv;
		delete[]this->consumEstimat;
	}
	//=
	ContractEnergie& operator=(const ContractEnergie& c)
	{
		if (this == &c)
		{
			return *this;
		}
		delete[]this->consumEfectiv;
		delete[]this->consumEstimat;
		delete[]this->numeClient;
		if (c.numeClient != nullptr)
		{
			this->numeClient = new char[strlen(c.numeClient) + 1];
			strcpy(this->numeClient, c.numeClient);
		}
		else {
			this->numeClient = new char[strlen("n/a") + 1];
			strcpy(this->numeClient, "n/a");
		}
		this->sursa = c.sursa;

		if (c.durata > 0) {
			this->durata = c.durata;
			this->consumEstimat = new double[c.durata];
			this->consumEfectiv = new double[c.durata];
			for (int i = 0; i < c.durata; i++) {
				if (c.consumEstimat != nullptr)
					this->consumEstimat[i] = c.consumEstimat[i];

				else {
					this->consumEstimat[i] = 0;
				}
				if (c.consumEfectiv != nullptr)
					this->consumEfectiv[i] = c.consumEfectiv[i];
				else
					this->consumEfectiv[i] = 0;

			}
		}
		else {
			this->durata = 0;
			this->consumEstimat = nullptr;
			this->consumEfectiv = nullptr;
		}
		this->pretKWh = c.pretKWh;
		return *this;

	}
	//getteri
	int getNrContract()const
	{
		return this->nrContract;
	}
	const char* getNumeClient()const
	{
		return this->numeClient;
	}
	int getDurata()const
	{
		return this->durata;
	}
	SursaEnergie getSursa()const
	{
		return this->sursa;
	}
	double getConsumEfectiv(int luna)const
	{
		if (luna<1 || luna>durata)return -1;
		return this->consumEfectiv[luna - 1];
	}
	double getConsumEstimat(int luna)const
	{
		if (luna <1 || luna>durata)return -1;
		return  this->consumEstimat[luna - 1];
	}
	//setteri 
	void setNumeClient(const char* numeNou)
	{
		if (numeNou != nullptr)
		{
			delete[]this->numeClient;
			this->numeClient = new char[strlen(numeNou) + 1];
			strcpy(this->numeClient, numeNou);

		}
	}
	void setSursa(SursaEnergie sursaNoua) {
		sursa = sursaNoua;
	}
	void setPretKWh(float pretNou)
	{
		if (pretNou > 0)
		{
			this->pretKWh = pretNou;

		}
	}
	friend ostream& operator<<(ostream& out, const ContractEnergie& c) {
		out << "Contract " << c.nrContract << " | " << c.numeClient << " | "
			<< numeSursa(c.sursa)
			<< " | " << c.durata << " luni | pret kWh: "
			<< c.pretKWh << endl;
		for (int i = 0; i < c.durata; i++)
			out << "  luna " << i + 1 << ": estimat " << c.consumEstimat[i]
			<< ", efectiv " << c.consumEfectiv[i] << endl;
		return out;
	}
	//op functie()pt amodifica valoarea consumului lunar efectiv dintr o luna
	bool operator()(int luna, double valoare)
	{
		if (luna<1 || luna>durata || valoare < 0)
			return false;
		consumEfectiv[luna - 1] = valoare;
		return true;
	}
	//op de conversie la double care va returna valoarea totala a dif lunare de consum
	explicit operator double()const
	{
		double suma = 0;
		for (int i = 0;i < durata;i++)
			suma += fabs(consumEfectiv[i] - consumEstimat[i]);
		return suma;
	}
	//metoda 1  luna cu cea mai mica diferenta de consum
	int lunaDiferentaMinima()const
	{
		if (durata == 0)
			return -1;
		int luna = 1;
		double min = fabs(consumEfectiv[0] - consumEstimat[0]);
		for (int i = 0;i < durata;i++)
		{
			double d = fabs(consumEfectiv[i] - consumEstimat[i]);
			if (d < min)
			{
				min = d;
				luna = i + 1;
			}
		}
		return luna;
	}

	//metoda2 valoarea totala a consumului efectiv
	double consumTotalEfectiv()const
	{
		double suma = 0;
		for (int i = 0;i < durata;i++)
			suma += consumEfectiv[i];
		return suma;
	}
	//implementarea functiei virtuale pure din fracturabil
	double valoareFactura()const
	{
		return consumTotalEfectiv() * pretKWh;
	}
	//fisier text
	friend ofstream& operator<<(ofstream& f, const ContractEnergie& c)
	{
		f << c.numeClient << endl;
		f << (int)c.sursa << endl;
		f << c.durata << endl;
		f << c.pretKWh << endl;
		for (int i = 0;i < c.durata;i++)
			f << c.consumEstimat[i] << endl;
		for (int i = 0;i < c.durata;i++)
			f << c.consumEfectiv[i] << endl;
		return f;

	}
	friend ifstream& operator>>(ifstream& f, ContractEnergie& c)
	{
		char buf[100];
		f >> ws;
		f.getline(buf, 100);
		delete[]c.numeClient;
		c.numeClient = new char[strlen(buf) + 1];
		strcpy(c.numeClient, buf);
		int s;
		f >> s;
		c.sursa = (SursaEnergie)s;

		int d;
		f >> d;
		f >> c.pretKWh;
		delete[]c.consumEfectiv;
		delete[]c.consumEstimat;
		if (d > 0)
		{
			c.durata = d;
			c.consumEstimat = new double[d];
			c.consumEfectiv = new double[d];
			for (int i = 0;i < d;i++)
				f >> c.consumEstimat[i];
			for (int i = 0;i < d;i++)
				f >> c.consumEfectiv[i];
		}
		else {
			c.durata = 0;
			c.consumEstimat = nullptr;
			c.consumEfectiv = nullptr;

		}
		return f;


	}
	void scriereInFisierBinar(fstream& f)const
	{
		int a = strlen(this->numeClient);
		f.write((char*)&a, sizeof(a));
		f.write(this->numeClient, a);

		int s = (int)sursa;
		f.write((char*)&s, sizeof(s));
		f.write((char*)&this->pretKWh, sizeof(this->pretKWh));
		f.write((char*)&this->durata, sizeof(this->durata));
		for (int i = 0;i < this->durata;i++)
			f.write((char*)&this->consumEstimat[i], sizeof(double));
		for (int i = 0;i < durata;i++)
			f.write((char*)&this->consumEfectiv[i], sizeof(double));

	}
	void citireDinFisierBinar(fstream& f)
	{
		int n = 0;
		f.read((char*)&n, sizeof(n));
		delete[]this->numeClient;
		this->numeClient = new char[n + 1];
		f.read(this->numeClient, n);
		this->numeClient[n] = '\0';
		int sursaInt;
		f.read((char*)&sursaInt, sizeof(sursaInt));
		this->sursa = (SursaEnergie)sursaInt;
		f.read((char*)&this->pretKWh, sizeof(this->pretKWh));
		int d = 0;
		f.read((char*)&d, sizeof(d));
		delete[]this->consumEfectiv;
		delete[]this->consumEstimat;
		if (d > 0)
		{
			this->durata = d;
			this->consumEfectiv = new double[d];
			this->consumEstimat = new double[d];
			for (int i = 0;i < d;i++)
				f.read((char*)&this->consumEstimat[i], sizeof(double));
			for (int i = 0;i < d;i++)
				f.read((char*)&this->consumEfectiv[i], sizeof(double));

		}
		else {
			this->durata = 0;
			this->consumEstimat = nullptr;
			this->consumEfectiv = nullptr;
		}
	}
};int ContractEnergie::contor = 0;
class ContractIndustrial :public ContractEnergie
{
private:
	float reducere;
public:

	ContractIndustrial() : ContractEnergie() {
		this->reducere = 0;
	}
	ContractIndustrial(const char* numeClient, SursaEnergie sursa, int durata, double* consumEstimat, double* consumEfectiv, float pretKWh, float reducere) : ContractEnergie(numeClient, sursa, durata, consumEstimat, consumEfectiv, pretKWh)
	{
		if (reducere > 0)
		{
			this->reducere = reducere;
		}
		else {
			this->reducere = 0;
		}
	}
	//suprascriere functia virtuala 
	double valoareFactura()const
	{
		return ContractEnergie::valoareFactura() * (1 - reducere / 100);

	}
};
int main()
{
	double estimat[] = { 100, 120, 150 };
	double efectiv[] = { 110, 118, 170 };


	ContractEnergie c0;
	cout << c0 << endl;
	ContractEnergie c1("Popescu Ion", solar, 3, estimat, efectiv, 0.8f);
	cout << c1 << endl;


	ContractEnergie c2 = c1;
	ContractEnergie c3;
	c3 = c1;
	cout << c3 << endl;

	c1(2, 121);
	cout << c1.getConsumEfectiv(2) << endl;
	cout << (double)c1 << endl;

	cout << "Luna cu diferenta minima: " << c1.lunaDiferentaMinima() << endl;   // 2
	cout << "Consum total efectiv: " << c1.consumTotalEfectiv() << endl;


	//clasa abstracta +late binding 
	ContractIndustrial ci("sc alfa srl", eoliana, 3, estimat, efectiv, 0.8f, 10);
	Facturabil* v[2];
	v[0]=&c1;
	v[1]=&ci;
    for(int i=0;i<2;i++)
	cout<<"factura"<<i+1<<" :"<<v[i]->valoareFactura()<<endl;


	ofstream fout("contract.txt");
	fout<<c1;
	fout.close();
	ifstream fin("contract.txt");
	fin>>c1;
	fin.close();

	//fisier binar
 fstream fbC("contarct.bin",ios::binary | ios::out);
 c1.scriereInFisierBinar(fbC);
 fbC.close();

 fstream fcC("contract.bin",ios::binary | ios::in);
 c1.citireDinFisierBinar(fcC);
 fcC.close();

}