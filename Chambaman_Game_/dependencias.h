#pragma once
#include <iostream>
#include <vector>
#include <Windows.h>
#include <string>
#include <conio.h>
#using <System.Drawing.dll>

using namespace std;
using namespace System;
using namespace System::Drawing; 

using vvi = vector<vector<int>>;
using vvc = vector<vector<char>>;

void gotoxy(int x, int y) {
	cout << "\033[" << y +1  << ";" << x + 1 << "H";
}
void imprimirMatriz(const vvi &matriz, int x, int y) {

	if (matriz.empty()) return; //para evitar crash;

	for (int i = 0; i < matriz.size(); i++) {
		gotoxy(x, y + i); // recordar
		for (int j = 0; j < matriz[0].size(); j++) {
			/*gotoxy(x+j, y + i);*/
			switch (matriz[i][j])
			{
			case 1: cout << "\033[38;2;255;255;255m"; break;
			case 2: cout << "\033[38;2;0;0;0m"; break;
			case 3: cout << "\033[38;2;231;230;230m"; break;
			case 4: cout << "\033[38;2;255;0;0m"; break ;
			case 5: cout << "\033[38;2;255;192;0m"; break;
			case 6: cout << "\033[38;2;255;255;0m"; break;
			case 7: cout << "\033[38;2;146;208;80m"; break;
			case 8: cout << "\033[38;2;0;176;240m"; break;
			case 9: cout << "\033[38;2;0;112;192m"; break;
			case 10: cout << "\033[38;2;0;32;96m"; break;
			case 11: cout << "\033[38;2;112;48;160m";  break;
			case 12: cout << "\033[38;2;131;60;12m";  break;
			case 13: cout << "\033[38;2;255;219;219m";  break;
			case 14: cout << "\033[38;2;255;242;204m";  break;
			case 15: cout << "\033[38;2;242;119;183m"; break;
			case 16: cout << "\033[38;2;165;165;165m";  break;
			case 17: cout << "\033[38;2;12;64;207m";  break;
			case 18: cout << "\033[38;2;89;89;89m";  break;
			case 19: cout << "\033[38;2;166;119;88m";  break;
			case 20: cout << "\033[38;2;0;176;80m";  break;
			case 21: cout << "\033[38;2;18;99;29m";  break;
			default:
				break;
			}
			if (matriz[i][j]== 0) {
				std::cout << " ";
			}
			else {
				cout << (char)(219);
			}

			cout << "\033[0m";
			
			
		}
		
	
	}

}
void imprimirMatriz(const vvi &fondo, const vvi& matriz, int x, int y) {

	if (matriz.empty() || fondo.empty()) return; //para evitar crash;

	for (int i = 0; i < matriz.size(); i++) {
		gotoxy(x, y + i);
		for (int j = 0; j < matriz[0].size(); j++) {

			switch (matriz[i][j])
			{
			case 1: cout << "\033[38;2;255;255;255m"; break;
			case 2: cout << "\033[38;2;0;0;0m"; break;
			case 3: cout << "\033[38;2;231;230;230m"; break;
			case 4: cout << "\033[38;2;255;0;0m"; break;
			case 5: cout << "\033[38;2;255;192;0m"; break;
			case 6: cout << "\033[38;2;255;255;0m"; break;
			case 7: cout << "\033[38;2;146;208;80m"; break;
			case 8: cout << "\033[38;2;0;176;240m"; break;
			case 9: cout << "\033[38;2;0;112;192m"; break;
			case 10: cout << "\033[38;2;0;32;96m"; break;
			case 11: cout << "\033[38;2;112;48;160m";  break;
			case 12: cout << "\033[38;2;131;60;12m";  break;
			case 13: cout << "\033[38;2;255;219;219m";  break;
			case 14: cout << "\033[38;2;255;242;204m";  break;
			case 15: cout << "\033[38;2;242;119;183m"; break;
			case 16: cout << "\033[38;2;165;165;165m";  break;
			case 17: cout << "\033[38;2;12;64;207m";  break;
			case 18: cout << "\033[38;2;89;89;89m";  break;
			case 19: cout << "\033[38;2;166;119;88m";  break;
			case 20: cout << "\033[38;2;0;176;80m";  break;
			case 21: cout << "\033[38;2;18;99;29m";  break;
			default:
				break;
			}
			if (matriz[i][j] == 0) {
				int valorFondo = fondo[y + i][x + j];

				switch (valorFondo)
				{
				case 1: cout << "\033[38;2;255;255;255m"; break;
				case 2: cout << "\033[38;2;0;0;0m"; break;
				case 3: cout << "\033[38;2;231;230;230m"; break;
				case 4: cout << "\033[38;2;255;0;0m"; break;
				case 5: cout << "\033[38;2;255;192;0m"; break;
				case 6: cout << "\033[38;2;255;255;0m"; break;
				case 7: cout << "\033[38;2;146;208;80m"; break;
				case 8: cout << "\033[38;2;0;176;240m"; break;
				case 9: cout << "\033[38;2;0;112;192m"; break;
				case 10: cout << "\033[38;2;0;32;96m"; break;
				case 11: cout << "\033[38;2;112;48;160m";  break;
				case 12: cout << "\033[38;2;131;60;12m";  break;
				case 13: cout << "\033[38;2;255;219;219m";  break;
				case 14: cout << "\033[38;2;255;242;204m";  break;
				case 15: cout << "\033[38;2;242;119;183m"; break;
				case 16: cout << "\033[38;2;165;165;165m";  break;
				case 17: cout << "\033[38;2;12;64;207m";  break;
				case 18: cout << "\033[38;2;89;89;89m";  break;
				case 19: cout << "\033[38;2;166;119;88m";  break;
				case 20: cout << "\033[38;2;0;176;80m";  break;
				case 21: cout << "\033[38;2;18;99;29m";  break;
				default:
					break;
				}

				if (valorFondo == 0) {
					cout << " ";
				}
				else {
					cout << (char)(219);
				}
			}
			else {
				cout << (char)(219);
			}

			cout << "\033[0m";
		}
	}
};
void borrarMatriz(const vvi& fondo, const vvi& matriz, int x, int y)
{
	if (matriz.empty() || fondo.empty()) return;

	int alto = matriz.size();
	int ancho = matriz[0].size();

	for (int i = 0; i < alto; i++) {
		gotoxy(x, y + i);

		for (int j = 0; j < ancho; j++) {

			int valor = fondo[y + i][x + j];  

			switch (valor)
			{
			case 1: cout << "\033[38;2;255;255;255m"; break;
			case 2: cout << "\033[38;2;0;0;0m"; break;
			case 3: cout << "\033[38;2;231;230;230m"; break;
			case 4: cout << "\033[38;2;255;0;0m"; break;
			case 5: cout << "\033[38;2;255;192;0m"; break;
			case 6: cout << "\033[38;2;255;255;0m"; break;
			case 7: cout << "\033[38;2;146;208;80m"; break;
			case 8: cout << "\033[38;2;0;176;240m"; break;
			case 9: cout << "\033[38;2;0;112;192m"; break;
			case 10: cout << "\033[38;2;0;32;96m"; break;
			case 11: cout << "\033[38;2;112;48;160m"; break;
			case 12: cout << "\033[38;2;131;60;12m"; break;
			case 13: cout << "\033[38;2;255;219;219m"; break;
			case 14: cout << "\033[38;2;255;242;204m"; break;
			case 15: cout << "\033[38;2;242;119;183m"; break;
			case 16: cout << "\033[38;2;165;165;165m"; break;
			case 17: cout << "\033[38;2;12;64;207m"; break;
			case 18: cout << "\033[38;2;89;89;89m"; break;
			case 19: cout << "\033[38;2;166;119;88m"; break;
			case 20: cout << "\033[38;2;0;176;80m"; break;
			case 21: cout << "\033[38;2;18;99;29m"; break;
			default: break;
			}

			if (valor == 0) {
				cout << " ";
			}
			else {
				cout << (char)(219);
			}

			cout << "\033[0m";
		}
	}
}

