#include <vector>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

// Variaveis globais
vector<vector<vector<int>>> tabela; // Tabela que contem valores das multiplicacoes e k
vector<vector<int>> multiplicacoes; // Vetor com resultados das multiplicacoes
vector<int> sequencia; // Vetor com inteiros das multiplicacoes
vector<int> valores; // Vetor com valores possiveis
int N, M, R; // Numero de valores possiveis, tamanho da sequencia, valor pretendido


void read_input() {
   
    cin >> N >> M;
    
    multiplicacoes.resize(N, vector<int>(N,0)); // Muda o tamanho da tabela e define os valores a 0


    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            cin >> multiplicacoes[i][j]; // guarda os valores da tabela de multiplicacoes
        }
    }

    for(int j = 0; j < M; j++) {
        int valor;
        cin >> valor;
        sequencia.push_back(valor); // guarda sequencia
        tabela.resize(M, vector<vector<int>>(M)); // resize da diagonal da tabela
        tabela[j][j].push_back(valor); // guarda diagonal tabela
    }

    cin >> R;
}



int completa_tabela(){ 
    if (sequencia.size() == 1)
        return sequencia[0];
    for (int i = 1; i < M; i++){ // i e o index da diagonal
        for (int j = 0; j < M-i ; j++){ // j e o index da linha
            if (i==1){ // resolve diagona 2
                    tabela[j][j+1].push_back(multiplicacoes[tabela[j][j][0]-1][tabela[j+1][j+1][0]-1]);
                }
            else{
                int c = j+i; // c corresponde ao index coluna
                valores.clear();
                for (int k = c-1; k >= j ; k--){ // k comeca no valor da coluna-1 e vai diminuindo até 
                    // encontrar mult desses valores e descobrir se esta dentro de tabela j,j+i. Guardar os k's e arranjar maneira de manter a ordem
                    
                    if (valores.size() == static_cast<std::vector<int>::size_type>(N)) // e preciso dar cast no valor de N para a comparacao funcionar
                        break;
                    for (int l = 0; static_cast<std::vector<int>::size_type>(l) < tabela[j][k].size(); l += 4){ //loop para obter index de valores da esquerda
                        for (int r = 0; static_cast<std::vector<int>::size_type>(r) < tabela[k+1][c].size(); r += 4){ //loop para obter index de valores da direita
                            
                            bool enc = false; // booleano para confirmar que foi encontrado
                            int mult = multiplicacoes[tabela[j][k][l]-1][tabela[k+1][c][r]-1]; //guarda o valor da multiplicacao


                            if(j == 0 && c == M-1){ // na ultima casa, apenas o interssa guardar o resultado se este for encontrado
                                if(mult == R){ 
                                
                                    valores.push_back(mult); // guarda o valor no vetor valores
                                    tabela[j][c].push_back(mult); // guarda o valor na tabela
                                    tabela[j][c].push_back(k); // guarda o k 
                                    tabela[j][c].push_back(l+1); // guarda a posicao no vetor do k esquerdo
                                    tabela[j][c].push_back(r+1);//guarda a posicao do k direto

                                    return R;
                                }
                            }

                            else{
                                for (int val : valores){ // confirma se o valor da multiplicacao ja foi registado
                                    if (val == mult){ 
                                        enc = true;
                                        break;
                                    }
                                }
                                if (!enc){ // adiciona o valor e os k's a tabela no final do vetor (k tem que estar com o valor de index 0)
                                    valores.push_back(mult); // guarda o valor no vetor valores
                                    tabela[j][c].push_back(mult); // guarda o valor na tabela
                                    tabela[j][c].push_back(k); // guarda o k 
                                    tabela[j][c].push_back(l+1); // guarda a posicao do k esquerdo
                                    tabela[j][c].push_back(r+1); //guarda a posicao do k direto

                                }
                            }
                        }
                    }
                }
            }
        }   
    }

    return 0;
}    

// fazer recursiva até k = 0, descobrindo k esquerda e k direita
// e possivel que nao seja preciso fazer T(j,j+1)

string traceback(int j, int c, int pos){ //recebe valores linha e coluna mais posicao do k no vetor

    if (j == c){ // retorna string quando so ha 1 valor
        return to_string(tabela[j][j][0]);
    }
    else if (j+1 == c){ // retorna string quando ha 2 valores
        return "(" + to_string(tabela[j][j][0]) +" "+ to_string(tabela[c][c][0]) +")";
    }
    else{ // chama a funcao recursivamente ate chegar aos casos finais (pos+1 e para chegar a posicao do k esquerda e pos+2 e para k direita)
        return "(" + traceback(j,tabela[j][c][pos],tabela[j][c][pos+1]) +" "+ traceback(tabela[j][c][pos]+1,c,tabela[j][c][pos+2]) +")";
    }
}




int main() {
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);

    read_input();
    if (completa_tabela() == R){
        cout << 1 << endl;
        cout << traceback(0, M-1, 1) << endl;
        // faz o string
    }
    else{
        cout << 0 << endl;
    }
    return 0;
}