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
	if (x < 0 || y < 0 || x > 200 || y > 100) return; // prevencion de crash: evita coordenadas invalidas
	cout << "\033[" << y + 1 << ";" << x + 1 << "H";
}

void imprimirMatriz(const vvi &matriz, int x, int y) {
	if (matriz.empty()) return;

	for (int i = 0; i < matriz.size(); i++) {
		gotoxy(x, y + i);
        string line = ""; // buffer:imprime la fila de golpe para evitar parpadeo (flicker) osea enves de imprimir cuadrito por cuadrito llamando 400 veces imprrime una fila entera de la matriz :v
        string lastColor = "";
		for (int j = 0; j < matriz[i].size(); j++) {
            string newColor = "";
			switch (matriz[i][j])
			{
			case 1: newColor = "\033[38;2;255;255;255m"; break;
			case 2: newColor = "\033[38;2;0;0;0m"; break;
			case 3: newColor = "\033[38;2;231;230;230m"; break;
			case 4: newColor = "\033[38;2;255;0;0m"; break;
			case 5: newColor = "\033[38;2;255;192;0m"; break;
			case 6: newColor = "\033[38;2;255;255;0m"; break;
			case 7: newColor = "\033[38;2;146;208;80m"; break;
			case 8: newColor = "\033[38;2;0;176;240m"; break;
			case 9: newColor = "\033[38;2;0;112;192m"; break;
			case 10: newColor = "\033[38;2;0;32;96m"; break;
			case 11: newColor = "\033[38;2;112;48;160m";  break;
			case 12: newColor = "\033[38;2;131;60;12m";  break;
			case 13: newColor = "\033[38;2;255;219;219m";  break;
			case 14: newColor = "\033[38;2;255;242;204m";  break;
			case 15: newColor = "\033[38;2;242;119;183m"; break;
			case 16: newColor = "\033[38;2;165;165;165m";  break;
			case 17: newColor = "\033[38;2;12;64;207m";  break;
			case 18: newColor = "\033[38;2;89;89;89m";  break;
			case 19: newColor = "\033[38;2;166;119;88m";  break;
			case 20: newColor = "\033[38;2;0;176;80m";  break;
			case 21: newColor = "\033[38;2;18;99;29m";  break;
			case 22: newColor = "\033[38;2;255;153;0m";  break;
			case 23: newColor = "\033[38;2;180;198;231m";  break;
			case 24: newColor = "\033[38;2;35;217;196m";  break;
			case 25: newColor = "\033[38;2;239;29;116m";  break;
			default: break;
			}
            
            if (newColor != lastColor) { line += newColor; lastColor = newColor; } // optimizacion: evita imprimir colores duplicados
			line += (matriz[i][j] == 0) ? ' ' : (char)219;
		}
        cout << line << "\033[0m"; // print line 
	}
}

void imprimirMatriz(const vvi &fondo, const vvi& matriz, int x, int y) {
	if (matriz.empty() || fondo.empty()) return; 

	for (int i = 0; i < matriz.size(); i++) {
		gotoxy(x, y + i);
        string line = ""; // buffer:imprime la fila de golpe para evitar parpadeo (flicker) osea enves de imprimir cuadrito por cuadrito llamando 400 veces imprrime una fila entera de la matriz :v
        string lastColor = "";
        
		for (int j = 0; j < matriz[i].size(); j++) {
            string newColor = "";
			switch (matriz[i][j])
			{
			case 1: newColor = "\033[38;2;255;255;255m"; break;
			case 2: newColor = "\033[38;2;0;0;0m"; break;
			case 3: newColor = "\033[38;2;231;230;230m"; break;
			case 4: newColor = "\033[38;2;255;0;0m"; break;
			case 5: newColor = "\033[38;2;255;192;0m"; break;
			case 6: newColor = "\033[38;2;255;255;0m"; break;
			case 7: newColor = "\033[38;2;146;208;80m"; break;
			case 8: newColor = "\033[38;2;0;176;240m"; break;
			case 9: newColor = "\033[38;2;0;112;192m"; break;
			case 10: newColor = "\033[38;2;0;32;96m"; break;
			case 11: newColor = "\033[38;2;112;48;160m";  break;
			case 12: newColor = "\033[38;2;131;60;12m";  break;
			case 13: newColor = "\033[38;2;255;219;219m";  break;
			case 14: newColor = "\033[38;2;255;242;204m";  break;
			case 15: newColor = "\033[38;2;242;119;183m"; break;
			case 16: newColor = "\033[38;2;165;165;165m";  break;
			case 17: newColor = "\033[38;2;12;64;207m";  break;
			case 18: newColor = "\033[38;2;89;89;89m";  break;
			case 19: newColor = "\033[38;2;166;119;88m";  break;
			case 20: newColor = "\033[38;2;0;176;80m";  break;
			case 21: newColor = "\033[38;2;18;99;29m";  break;
			case 22: newColor = "\033[38;2;255;153;0m";  break;
			case 23: newColor = "\033[38;2;180;198;231m";  break;
			case 24: newColor = "\033[38;2;35;217;196m";  break;
			case 25: newColor = "\033[38;2;239;29;116m";  break;
			default: break;
			}
            
			if (matriz[i][j] == 0) {
                int valorFondo = 0;
                if (y + i >= 0 && y + i < (int)fondo.size() && x + j >= 0 && x + j < (int)fondo[0].size()) {
				    valorFondo = fondo[y + i][x + j];
                }

				switch (valorFondo)
				{
				case 1: newColor = "\033[38;2;255;255;255m"; break;
				case 2: newColor = "\033[38;2;0;0;0m"; break;
				case 3: newColor = "\033[38;2;231;230;230m"; break;
				case 4: newColor = "\033[38;2;255;0;0m"; break;
				case 5: newColor = "\033[38;2;255;192;0m"; break;
				case 6: newColor = "\033[38;2;255;255;0m"; break;
				case 7: newColor = "\033[38;2;146;208;80m"; break;
				case 8: newColor = "\033[38;2;0;176;240m"; break;
				case 9: newColor = "\033[38;2;0;112;192m"; break;
				case 10: newColor = "\033[38;2;0;32;96m"; break;
				case 11: newColor = "\033[38;2;112;48;160m";  break;
				case 12: newColor = "\033[38;2;131;60;12m";  break;
				case 13: newColor = "\033[38;2;255;219;219m";  break;
				case 14: newColor = "\033[38;2;255;242;204m";  break;
				case 15: newColor = "\033[38;2;242;119;183m"; break;
				case 16: newColor = "\033[38;2;165;165;165m";  break;
				case 17: newColor = "\033[38;2;12;64;207m";  break;
				case 18: newColor = "\033[38;2;89;89;89m";  break;
				case 19: newColor = "\033[38;2;166;119;88m";  break;
				case 20: newColor = "\033[38;2;0;176;80m";  break;
				case 21: newColor = "\033[38;2;18;99;29m";  break;
				case 22: newColor = "\033[38;2;255;153;0m";  break;
				case 23: newColor = "\033[38;2;180;198;231m";  break;
				case 24: newColor = "\033[38;2;35;217;196m";  break;
				case 25: newColor = "\033[38;2;239;29;116m";  break;
				default: break;
				}

				if (valorFondo == 0) {
                    if (lastColor != "") { line += "\033[0m"; lastColor = ""; }
					line += " ";
				}
				else {
                    if (newColor != lastColor) { line += newColor; lastColor = newColor; } // optimizacion: evita imprimir colores duplicados
					line += (char)(219);
				}
			}
			else {
                if (newColor != lastColor) { line += newColor; lastColor = newColor; } // optimizacion: evita imprimir colores duplicados
				line += (char)(219);
			}
		}
        cout << line << "\033[0m"; 
	}
}

void borrarMatriz(const vvi& fondo, const vvi& matriz, int x, int y)
{
	if (matriz.empty() || fondo.empty()) return;

	int alto = (int)matriz.size();
	int ancho = (int)matriz[0].size();

	for (int i = 0; i < alto; i++) {
		gotoxy(x, y + i);
        string line = ""; // buffer:imprime la fila de golpe para evitar parpadeo (flicker) osea enves de imprimir cuadrito por cuadrito llamando 400 veces imprrime una fila entera de la matriz :v
        string lastColor = "";

		for (int j = 0; j < ancho; j++) {
            int valor = 0;
            if (y + i >= 0 && y + i < fondo.size() && x + j >= 0 && x + j < fondo[0].size()) {
			    valor = fondo[y + i][x + j];  
            }

            string newColor = "";
			switch (valor)
			{
			case 1: newColor = "\033[38;2;255;255;255m"; break;
			case 2: newColor = "\033[38;2;0;0;0m"; break;
			case 3: newColor = "\033[38;2;231;230;230m"; break;
			case 4: newColor = "\033[38;2;255;0;0m"; break;
			case 5: newColor = "\033[38;2;255;192;0m"; break;
			case 6: newColor = "\033[38;2;255;255;0m"; break;
			case 7: newColor = "\033[38;2;146;208;80m"; break;
			case 8: newColor = "\033[38;2;0;176;240m"; break;
			case 9: newColor = "\033[38;2;0;112;192m"; break;
			case 10: newColor = "\033[38;2;0;32;96m"; break;
			case 11: newColor = "\033[38;2;112;48;160m";  break;
			case 12: newColor = "\033[38;2;131;60;12m";  break;
			case 13: newColor = "\033[38;2;255;219;219m";  break;
			case 14: newColor = "\033[38;2;255;242;204m";  break;
			case 15: newColor = "\033[38;2;242;119;183m"; break;
			case 16: newColor = "\033[38;2;165;165;165m";  break;
			case 17: newColor = "\033[38;2;12;64;207m";  break;
			case 18: newColor = "\033[38;2;89;89;89m";  break;
			case 19: newColor = "\033[38;2;166;119;88m";  break;
			case 20: newColor = "\033[38;2;0;176;80m";  break;
			case 21: newColor = "\033[38;2;18;99;29m";  break;
			case 22: newColor = "\033[38;2;255;153;0m";  break;
			case 23: newColor = "\033[38;2;180;198;231m";  break;
			case 24: newColor = "\033[38;2;35;217;196m";  break;
			case 25: newColor = "\033[38;2;239;29;116m";  break;
			default: break;
			}

            if (valor == 0) {
                if (lastColor != "") { line += "\033[0m"; lastColor = ""; }
                line += " ";
            } else {
                if (newColor != lastColor) { line += newColor; lastColor = newColor; } // optimizacion: evita imprimir colores duplicados
                line += (char)(219);
            }
		}
        cout << line << "\033[0m";
	}
}
