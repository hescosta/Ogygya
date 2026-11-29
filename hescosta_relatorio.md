## inicio do jogo, o que fizemos?

Antes de iniciar a programacao do jogo, decidi conigurar o ambiente de trabalho da nossa dupla, nesse caso o git e github. Ja utilizava o git em pastas e projetos pessoais, mas nunca havia utilizado-o para trabalhos em grupo e junto com o github. Sendo assim, em 5 de novmebro, comecei a aprender mais alguns comandos de git e como fazer a integracao com um repositorio publico no github. Criei o repositorio "Ogygya" (que éh a ilha em que Odisseu passou 8 anos preso com Calipso, ja que o jogo éh sobre sair de uma ilha...) e vinculei a minha chave publica de ssh com minha conta do github, alem de configurar a url de acesso remoto no meu repositorio git local. Sobre o uso de IA, utilizei bastamte o Gemini para aprender os commandos de git, pedi para ele me listar os comandos basicos e me dizer o "workflow" basico de git e github. No dia seguinte tornei minha dupla um contribuidor do projeto, e assim foi configurado o nosso ambiente de desenvolvimento remoto.


Começamos a fazer o trabalho no dia 6 de novembro, quando vimos que estavamos chegando perto das datas de apresentaçao

Inicialmente, nao tinhamos muita ideia de como implementar o jogo pedido no enunciado utilizando a Raylib, entao, para ir montando familiaridade com a bibliotece, decidimos interagir um pouco com os exemplos disponiveis no site da Raylib.

Em uma chamda de google meet, eu fui pegando exempos de codigo do site da Raylib, baixando e compilando na minha maquina, enquanto eu transmitia a minha tela para minha dupla. Enquanto estavamos rodando os exemplos, ficavamos sugerindo e testando alteraçoes no codigo dos exemplos, modificando parametros de certas chamadas de funcoes, alterando a cor e dimensao de objetos desenhados na tela, alterando mensagens, etc. Dessa forma, fomos entendendo mais o funcionamento da Raylib e logo em seguida tentamos fazer algo proprio. 

Pegamos o exemplo mais simples do site da Raylib: o exemplo de abertura de janela. Esse exemplo possui um codigo bem limpo e comentado, em que ele praticamente te ensina a como atualizar o loop da Raylib, mostrando o que cada parte do codigo fazia, onde iniciava e terminava o loop, e onde nos deveriamos chamar as funçoes de desenho e implementar a logica do jogo. Para comecar de forma simples, decidimos fazer um menu que tivesse 2 botoes para serem clicados com o "mouse". Assim, descobrimos como utilizar as funçoes de texto, de desenho de formas, e também aprendemos a como definir areas que detectassem eventos (como o clique de um mouse). A partir disso, fizemos o nosso menu, uma tela branca com dois botoes dizendo "Iniciar jogo" e "Sair do jogo" e que, se clicados, ambos fechavam o jogo. Foi algo bem simples, mas so essa interaçao com a Raylib ja foi suficiente para nos dar mais familiaridade com as funçoes da biblioteca grafica, isso nos deu uma noçao melhor de como implementar o jogo na raylib, como carregar o mapa, mudar os estados do jogo... 

Mais tarde, no dia 11 de novembro, tentei fazer utilizar o VS Code para programar, e configurei alguns itens da pasta .vscode que agora esta presente no nosso repositorio. No fim das contas, nao utilizamos o vscode, mas decidi relatar aqui mesmo assim.

## Lendo o mapa.txt e desenhando elementos do jogo

No dia 24 de novembro, vi que estava bem perto da data de entrega, e me pus para trabalhar. Para organizar a efetuacao do trabalho, criei o arquivo TODO.md que listava as coisas que deveriam ser feitas em dado momento do trabalho e em que prioridade. O TODO.md era alterado regularmente conforme o trabalho ia avancando e as prioridades iam mudando. 

No TODO, coloquei que a primeira coisa a ser feita deveria ser logica basica do jogo, que eh o desenho do mapa e seus elementos, a movimentacao do jogador e a interacao com elementos do mapa. 

Bom, comecei entao por tentar desenhar algo na tela em forma de uma grade, uma tabela com várias celulas. Inicialmente, pensei que a Raylib possuia alguma implementaçao ja pronta (tipo um struct "grid" e funcoes para manipula-lo), mas nao havia. Vi entao que eu teria que implementar minha propria grade, o que foi muito mais divertido e empoderante~[essa palavra existe?] do que se tivesse algo pronto. Comecei a desenhar retangulos dentro de dois "for"s e utilizei os indices i e j para definir as posiçoes ondes tais formas deveriam ser desenhadas. O resultado foi uma tabela de retangulos, que era o que eu queria. Depois criei uma matriz e a percorri dentro dos "for"s junto com algumas condicinais para verificar o estado dos elementos da matriz. Com isso conseguia desenhar uma grade cuja composicao depende do estado de uma matriz, isto eh, consegui o mapa lendo que uma matriz de caracteres! Depois disso, bastava fazer a leitura do arquivo de texto e carregar o tamanho do mapa, que são os dois primeiros numeros do arquivo de texto, e os elementos do mapa, que e o resto do corpo do arquivo (de texto). Dessa forma, "consegui" desenhar os elementos do mapa.txt na tela.

O "consegui" esta entre aspas pois o desenho nao estava como eu queria. O mapa estava desenhado na vertical, o que me fez começar a desenvolver metodos para debugar o codigo. Nao sabia onde estava o problema, se a matriz que carrega o mapa estava invertida, ou se na parte de desenhar, dentro dos loops "for", que o desenho estava saindo invertido. Escrevi a funcao print_matrix que imprime no terminal o conteudo da matriz. Enquanto escrevia essa funcao, pensei que não seria uma boa ideia declarar varias funcoes auxiliares, que não têm tanta relaçao com loop principal do jogo, entao decidi criar o header mapa.h e o arquivo mapa.c. Nesses arquivos escrevi uma constante e a funcao print_matrix. [chegando no presente] Ate agora nao coloquei mais nada nesse header e arquivo .c, mas pelo menos foi uma tentativa de modularizar o nosso codigo.

Além disso, renomeei o menu.c (que era onde essas modificaçoes estavam sendo feitas) para main.c e acabei com a funcionalidade de menu do nosso jogo, momentaneamente. O menu.c esta são e salvo em commits passados.

Enfim, nesse momento, o nosso codigo abria uma janela com o mapa desenhado na vertical, e a aparencia do mapa era quadrados amarelos para as paredes, quadrados vermelhos e o resto (espaço vazio, coletaveis, o jogador). Esses foram os acontecimentos do dia 24.




