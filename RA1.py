#Joao Victor Roth Tozzo Alfredo
#Grupo ?
import numpy as np
mem = None
memoria = None
#with open("assembly.c", "a") as arquivo:  # "a" de append
#    arquivo.write(codigo)

def soma(lista, lista2, mem, memoria):
    print(lista)
    print(lista2)
    for caractere in lista:
        if caractere == "+":
            indice = lista.index("+")
            print("indice", indice)
            resultado = np.float16(float(lista[indice-2])) + np.float16(float(lista[indice-1]))
            print("resultdo antes", resultado)
            print("lista antes", lista)
            del lista[indice-2:indice+1]
            lista.insert(indice-2, resultado.item())
            print("lista dps del",lista)
            '''  with open("codigo.txt", "a") as arquivo:
                 arquivo.write(f'\n    "ldi r16, {a}\\n"      // Carrega {a}\n')
                 arquivo.write(f'    "ldi r17, {b}\\n"      // Carrega {b}\n')
                 arquivo.write(f'    "add r16, r17\\n"      // Soma {a} + {b}\n')'''
            algebrica(lista, lista2, mem, memoria)
    

def subtracao(lista):
    for caractere in lista:
        if caractere == "-":
            indice = lista.index("-")
            print("indice", indice)
            resultado = np.float16(float(lista[indice-2])) - np.float16(float(lista[indice-1]))
            print("resultdo antes", resultado)
            print("lista antes", lista)
            del lista[indice-2:indice+1]
            lista.insert(indice-2, resultado.item())
            print("lista dps del",lista)
            algebrica(lista, lista2, mem, memoria)


def multiplicacao(lista):
    for caractere in lista:
        if caractere == "*":
            indice = lista.index("*")
            print("indice", indice)
            resultado = np.float16(float(lista[indice-2])) * np.float16(float(lista[indice-1]))
            print("resultdo antes", resultado)
            print("lista antes", lista)
            del lista[indice-2:indice+1]
            lista.insert(indice-2, resultado.item())
            print("lista dps del",lista)
            algebrica(lista, lista2, mem, memoria)


def divisaoreal(lista):
    for caractere in lista:
        if caractere == "|":
            indice = lista.index("|")
            print("indice", indice)
            resultado = np.float16(float(lista[indice-2])) / np.float16(float(lista[indice-1]))
            print("resultdo antes", resultado)
            print("lista antes", lista)
            del lista[indice-2:indice+1]
            lista.insert(indice-2, resultado.item())
            print("lista dps del",lista)
            algebrica(lista, lista2, mem, memoria)


def divisaointeiros(lista):
    for caractere in lista:
        if caractere == "/":
            indice = lista.index("/")
            print("indice", indice)
            resultado = float(lista[indice-2]) // float(lista[indice-1])
            print("resultdo antes", resultado)
            print("lista antes", lista)
            del lista[indice-2:indice+1]
            lista.insert(indice-2, resultado)
            print("lista dps del",lista)
            algebrica(lista, lista2, mem, memoria)


def restodivisao(lista):
    for caractere in lista:
        if caractere == "%":
            indice = lista.index("%")
            print("indice", indice)
            resultado = float(lista[indice-2]) % float(lista[indice-1])
            print("resultdo antes", resultado)
            print("lista antes", lista)
            del lista[indice-2:indice+1]
            lista.insert(indice-2, resultado.item())
            print("lista dps del",lista)
            algebrica(lista, lista2, mem, memoria)


def potenciacao(lista):
    for caractere in lista:
        if caractere == "^":
            indice = lista.index("^")
            print("indice", indice)
            expoente = float(lista[indice-1])
            if not expoente.is_integer() or expoente < 0:
                print("O expoente precisa ser um numero inteiro positivo:", expoente)
                del lista[indice-2:indice+1]
                break
            resultado = np.float16(float(lista[indice-2])) ** expoente
            print("resultdo antes", resultado)
            print("lista antes", lista)
            del lista[indice-2:indice+1]
            lista.insert(indice-2, resultado.item())
            print("lista dps del",lista)
            algebrica(lista, lista2, mem, memoria)


def res(lista):
    for caractere in lista:
        if caractere == "RES":
            indice = lista.index("RES")
            print("indice RESS", indice)
            print("numero voltar",lista[indice-1])
            token = int(lista[indice-1])
            print("Token", token)
            print("listinhaaa antes", lista)
            valor = lista[indice-1-token]
            print("valorrr", valor)
            lista.pop(indice)
            lista.pop(indice-1)
            lista.insert(indice-1, valor)
            print("listinhaaa dps", lista)
            algebrica(lista, lista2, mem, memoria)


def vmem(lista, lista2, mem, memoria):
    i = 0
    print("entrou vmem")
    for caractere in lista2:
        if caractere == "M" and lista2[i-1] == "(" and lista2[i+3] == ")" and mem == 0:
            print("entrou if")
            indice = lista.index("MEM")
            zero = 0
            lista.pop(indice)
            print("indice mem0:", indice)
            novo_indice = lista2.index("M")
            print("indice mem0:", novo_indice)
            del lista2[novo_indice-1:novo_indice+4]
            lista2.insert(novo_indice-1, zero)
            memoria = 0
            print("lista dpsss", lista)
            print("lista2 dpsss", lista2)
            mem = 1
            algebrica(lista, lista2, mem, memoria)
        
        if caractere == "M" and lista2[i-1] == " " and lista2[i+3] == ")" :
            print("ALOCACAO MEMORIA")
            print("iiii= ", i)
            del lista2[i-1:i+3]
            print(lista2)
            for caractere in lista:
                if caractere == "MEM":
                    indice = lista.index("MEM")
                    print("indice_mem: ", indice)
                    memoria = lista[indice-1]
                    print(memoria)
                    print("lista antes pop", lista)
                    lista.pop(indice)
                    lista.pop(indice-1)
                    print("lista dps pop", lista)
                    print(lista2)
                    algebrica(lista, lista2, mem, memoria)

        if caractere == "M" and lista2[i-1] == " " and lista2[i+3] == " " :
            del lista2[i-1:i+3]
            print("ALOCACAOOOOO", memoria)
            for caractere in lista:
              if caractere == "MEM":
                indice = lista.index("MEM")
                lista.pop(indice)
                lista.insert(indice, memoria)
                print(lista)
                print(lista2)
                algebrica(lista, lista2, mem, memoria)

        if caractere == "M" and lista2[i-1] == "(" and lista2[i+3] == " " :
            del lista2[i-1:i+3]
            print("ALOCACAOOOO 22222", memoria)
            for caractere in lista:
                if caractere == "MEM":
                    indice = lista.index("MEM")
                    lista.pop(indice)
                    lista.insert(indice, memoria)
                    print(lista)
                    print(lista2)
                    algebrica(lista, lista2, mem, memoria)

        i = i + 1  
    

def algebrica(lista, lista2, mem, memoria):
    for caractere in lista:
        if caractere == "+":
            print("entrei soma")
            soma(lista, lista2, mem, memoria)
        if caractere == "-":
            print("entrei subtracao")
            subtracao(lista)
        if caractere == "*":
            print("entrei multiplicacao")
            multiplicacao(lista)
        if caractere == "|":
            print("entrei divisao real")
            divisaoreal(lista)
        if caractere == "/":
            print("entrei divisao inteiros")
            divisaointeiros(lista)
        if caractere == "%":
            print("entrei resto divisao")
            restodivisao(lista)
        if caractere == "^":
            print("entrei potenciacao")
            potenciacao(lista)
        if caractere == "RES":
            print("entrei RES")
            res(lista)
        if caractere == "MEM":
                print("entrei MEM")
                vmem(lista, lista2, mem, memoria)


with open("expr.txt", "r") as arquivo:
    conteudo = arquivo.read()
    expressao = conteudo.replace("(", "").replace(")", "")
    lista2 = list(conteudo)
    print("CONTEUDOOOO", lista2)
    for caractere in lista2:
        if caractere == "M":
            indice_mem = lista2.index("M")
            if lista2[indice_mem + 3] == ")" and lista2[indice_mem - 1] == "(":
                mem = 0
            else:
                mem = 1
            break
    lista = expressao.split()

algebrica(lista, lista2, mem, memoria)
print(lista)