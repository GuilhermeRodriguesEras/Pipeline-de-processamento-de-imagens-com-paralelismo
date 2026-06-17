[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/H6MbG3kO)

# Pipeline de processamento de Imagens

Este projeto apresenta a implementação do mesmo pipeline de processamento de imagens em quatro versões diferentes: sequencial, paralela com pthreads, paralela com OpenMP e paralela com Cuda.

## Building

Para buildar o projeto, basta utilizar os seguintes comandos, a depender de qual versão você quer buildar:
- `make sequencial` para versão sequencial
- `make pthreads` para versão em pthreads
- `make openmp` para versão em OpenMP
- `make cuda` para versão em Cuda

Em adição aos programas de processamento de imagens, existem outros dois programas auxiliares:
- `make generator` para buildar um programa que gera imagens de teste
- `make checkerPSNR` para buildar o programa que compara o PSNR para ver se as imagens são semelhantes o suficiente para serem consideradas iguais
- `make checkerSimilarity` para buildar o programa que compara a porcentagem que as imagens são iguais

## Executando os programas

Todas as versões do programa de processamento de imagens possui os mesmos parâmetros:

```
./<exec-name> <input> <output> <m> <threshold> <sharpen-factor>
```

Onde:
- *exec-name* é o nome da versão a ser utilizada (main, pmain, ompmain, cudamain)
- *input* é o caminho da imagem a ser processada
- *output* é o caminho para salvar a imagem final
- *m*, *threshold*, *sharpen-factor* são os parâmetros utilizados na configuração dos filtros de processamento

Além disso, as versões paralelas possuem algum parâmetros próprios. Para as versões em pthreads e OpenMP pode-se configurar o número de threads com um parâmetro opcional após os parâmetros já citados.
