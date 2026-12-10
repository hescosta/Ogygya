TODO:
1. ~~Ajeitar o mapa (ele está desenhado na vertical) FEITO~~
2. ~~Desenhar os diferentes elementos do mapa FEITO~~
3. ~~Fazer movimentacao do jogador FEITO~~
4. ~~Fazer colisao do jogador FEITO~~
5. ~~Fazer coletaveis e vitoria do jogo FEITO~~
6. ~~Modulariação do código FEITO~~

7. atualizar a README.md, tem bem pouca coisa nela
0. ~~impedir que o jogador saia do mapa FEITO~~
0. ~~mostrar mensagem ao fazer movimento invalido FEITO~~
0. ~~no espaço de vitória, dizer quantos critais são necessários para ganhar~~
8. ~~deixar a função 'Move()' estritamente com a funcionalidade de movimento, pois ela também apaga os itens que foram pegos. Acho que é melhor que cada interação gerencie seu próprio desenho. FEITO~~
9. Decorar o jogo, deixar ele bonito
10. Deixar o jogo divertido, mudar o mapa, talvez adicionar novas fases...

ULTIMAS COISAS QUE FALTAM
1. ~~pegar energia e cristais do arquivo mapa.txt~~
2. Botão de desistir* (eu fiz um botao que quando apertado abre a tela de derrota, sera que conta?)
3. ~~impedir que a energia fique negativa (a armdilha pode fazer isso)~~
4. ~~mostrar turnos~~ e última mensagem (???) (O jogo esta mostrando turnos, mas não a última mensagem) 
5. README 
6. RELATORIO TECNICO Feito
7. RELATORIO INDIVIDUAL Feito
8. SLIDES Feito

-----

O que deve ser feito? Basicamente tudo...

Temos que começar pelo início: o mapa (matriz)

Não precisamos nos preocupar com menu e outros detalhes agora, depois podemos implementa-los. O mais importate é a logica basica do jogo, que se baseia em elementos interagindo num mapa, numa matriz.

#1. Fazer uma mapa no raylib com matrizes

O raylib parece não ter uma maneira padrão de construir uma grade de células, portanto devemos utilizar uma matriz pra representar a grade e o estado de cada célula, e utilizar o raylib para fazer uma representação gŕafica dessa grade. 


## Update!

Já fiz o main.c ler um arquivo de texto (mapa.txt) e desenhar o mapa na tela.
O problema é que o mapa está na vertical, e ainda não descubri o porquê...

## Update! 

Ja fizemos a base fundamental do jogo: desenho do mapa, movimentacao e colisao do jogador, interacao do jogador com elementos do mapa

O que falta?
- decoracao, o jogo esta muito simples
- ~~modularizar o codigo, esta tudo dentro do main.c e esta tudo implementado direto na funcao main~~
- ~~organizar o codigo, o codigo esta "macarronico", eh necessario deixar o codigo mais legivel, separar a main em outras funcoes, adicionar comentarios~~
- relatorio do trabalho, temos que fazer o relatorio tecnico e individual, mais sobre em "Relatorio"

###Relatorio

Para que tenhamos material para escrever o relatorio, acho que éh uma boa pratica cada um de nos fazer um proto-relatorio: um arquivo/documento em que nos dizemos nosso planejamento antes da implementacao, e falamos sobre a implementacao completa que fizemos. Esse relatorio pode ser algo meio cru (sem muito formalismo), algo como um diário, em que nos escrevemos o que planejamos e fizemos em cada sessao de codigo. 

Esse "diario" servira para compor o relatorio individual e o relatorio tecnico (talvez ateh um pouco do README.md), para que a gente nao chegue na hora de escrever o relatorio e nao tenhamos assunto para falar. Com esses "diarios" vamos ter assunto para falar nos relatorios.

## Update!
O código já está modularizado e possui uma boa 'arquitatura' para modificações futuras. O loop do jogo pode ser modificado com base em estados, e cada ação dentro do jogo (movimento, coleta de itens, evento especial) pode ser representado como uma função. O que falta agora então? O que eu vejo que falta:
1. Decoração, temos que colocar alguns sprites, o jogo ta feio (talvez tambem fazer algumas funções de desenho para alguns elementos);
2. Mudar o mapa, temos que desenvolver outros mapas e talvez fases;
Acho que é isso, a parte da lógica do jogo já está solidamente implementada, faltando só a parte estética, e a de entretenimento (nosso jogo tem que ser minimamente divertido, coisa que ele ainda não é).
