# MINIX 3 — Implementação da System Call `get_proc_count()`

## 1. Sobre o Projeto

Este projeto foi desenvolvido para a disciplina de **Sistemas Operacionais**, com o objetivo de explorar a arquitetura de microkernel do MINIX 3 por meio da implementação de uma nova chamada de sistema (*System Call*).

A chamada desenvolvida, denominada `get_proc_count()`, tem como finalidade retornar a quantidade de processos registrados como ativos no sistema operacional.

O trabalho envolve modificações no Process Manager (PM), integração com a biblioteca C (libc), desenvolvimento de um programa de teste em linguagem C e recompilação do sistema operacional.

### Integrantes

- **Rafael Rocha**
- **Maria Clara**

### Informações do projeto

| Informação | Descrição |
|---|---|
| Disciplina | Sistemas Operacionais |
| Sistema operacional | MINIX 3.3.0 |
| Linguagem | C |
| Virtualização | Oracle VirtualBox |
| Controle de versão | Git e GitHub |
| System Call | `get_proc_count()` |

---

## 2. Objetivos

### Objetivo geral

Compreender o funcionamento das chamadas de sistema em uma arquitetura baseada em microkernel, implementando uma funcionalidade no MINIX 3 e disponibilizando seu uso por meio de um programa em C.

### Objetivos específicos

- Instalar e configurar o MINIX 3 em uma máquina virtual.
- Obter o código-fonte do sistema operacional.
- Recompilar o MINIX original para validar o ambiente.
- Implementar a lógica de contagem de processos no Process Manager.
- Registrar a nova chamada de sistema.
- Criar uma interface para a chamada por meio da libc.
- Desenvolver um programa em C para testar seu funcionamento.
- Documentar a implementação, os testes e as dificuldades encontradas.
- Versionar o desenvolvimento utilizando Git e GitHub.

---

## 3. Tecnologias e Ferramentas

**MINIX 3.3.0:** sistema operacional utilizado para estudar e modificar componentes de sua arquitetura baseada em microkernel.

**Linguagem C:** utilizada para implementar a chamada no Process Manager e desenvolver o programa de teste.

**Oracle VirtualBox:** responsável pela execução do MINIX em uma máquina virtual, sem necessidade de substituir o sistema operacional principal.

**Git e GitHub:** utilizados no controle de versão, organização dos arquivos e registro das contribuições da dupla.

**OpenSSH e SCP:** utilizados para estabelecer a comunicação entre o Windows e a máquina virtual e transferir arquivos.

**Clang e Binutils:** ferramentas instaladas no MINIX para permitir a compilação dos componentes do sistema.

---

## 4. Estrutura do Repositório

A organização planejada para o projeto é:

```text
minix3-get-proc-count/
│
├── README.md
│
├── docs/
│   └── images/
│       ├── 01_kernel_original_compilado.png.jpeg
│       └── 02_teste_get_proc_count.png
│
├── minix_modifications/
│   ├── minix/
│   │   ├── include/
│   │   │   └── minix/
│   │   │       └── callnr.h
│   │   ├── servers/
│   │   │   └── pm/
│   │   │       ├── misc.c
│   │   │       ├── proto.h
│   │   │       └── table.c
│   │   └── lib/
│   │       └── libc/
│   │           └── sys/
│   │               ├── get_proc_count.c
│   │               └── Makefile.inc
│   └── include/
│       └── unistd.h
│
└── user_program/
    └── test_proc_count.c
```

**Observação:** essa é a estrutura planejada para a versão final. Os arquivos ainda serão organizados e integrados conforme o desenvolvimento. Não é necessário enviar todo o código-fonte original do MINIX ao repositório, apenas os arquivos modificados e os materiais produzidos pela dupla.

---

## 5. Preparação do Ambiente

### 5.1. Configuração da máquina virtual

O ambiente foi preparado utilizando o Oracle VirtualBox com as seguintes configurações:

| Recurso | Configuração |
|---|---|
| Sistema | MINIX 3.3.0 |
| Memória RAM | 2048 MB |
| Processadores | 1 CPU |
| Disco virtual | 16 GB |
| Tipo de rede | NAT |
| Placa de rede | AMD LANCE |
| Configuração de IP | DHCP |

A instalação foi realizada a partir da imagem ISO do MINIX 3.3.0.

Após finalizar a instalação, a ISO foi removida da unidade óptica virtual para permitir a inicialização pelo disco instalado.

### 5.2. Instalação das ferramentas

O gerenciador de pacotes `pkgin` foi utilizado para preparar o ambiente:

```sh
pkgin update
pkgin install git-base
pkgin install openssh
pkgin install clang
pkgin install binutils
```

As ferramentas foram necessárias para obter os arquivos do sistema, realizar a transferência entre o Windows e a máquina virtual e executar a compilação.

### 5.3. Comunicação entre Windows e MINIX

Foi configurado o servidor OpenSSH no MINIX e realizado o redirecionamento da porta 2222 do Windows para a porta 22 da máquina virtual.

A conexão foi realizada pelo PowerShell:

```powershell
ssh -p 2222 root@127.0.0.1
```

Para enviar o código-fonte compactado do Windows para o MINIX, foi utilizado o SCP:

```powershell
scp -O -P 2222 "C:\Users\USUARIO\Downloads\minix-3.3.0.tar.gz" root@127.0.0.1:/usr/
```

O endereço `127.0.0.1` representa o próprio computador Windows, enquanto o redirecionamento de portas do VirtualBox encaminha a conexão para o MINIX.

Essa configuração foi utilizada exclusivamente no ambiente local de desenvolvimento.

---

## 6. Código-fonte e Compilação Original

O código-fonte correspondente à versão 3.3.0 do MINIX foi obtido pelo GitHub e transferido para a máquina virtual.

Após a transferência, o arquivo foi extraído:

```sh
cd /usr
tar -xzvf minix-3.3.0.tar.gz
```

Em seguida, a pasta extraída foi organizada em `/usr/src`:

```sh
mv /usr/minix-3.3.0 /usr/src
```

Para verificar a estrutura:

```sh
cd /usr/src
ls
```

Foram identificados diretórios importantes, como:

- `minix/`
- `include/`
- `lib/`
- `releasetools/`

### 6.1. Compilação do sistema original

Antes de modificar os componentes do MINIX, foi realizada a recompilação original:

```sh
cd /usr/src
make build
```

Após a instalação das dependências necessárias e a resolução dos problemas encontrados, o processo foi finalizado com sucesso.

O terminal apresentou:

```text
Done.
Build started at:  Sun Nov 29 18:51:47 GMT 2026
Build finished at: Sun Nov 29 19:04:16 GMT 2026
```

A compilação levou aproximadamente 12 minutos e 29 segundos.

### Evidência da compilação

![Compilação original do MINIX 3](docs/images/01_kernel_original_compilado.png.jpeg)

A captura de tela demonstra que o processo de compilação original foi concluído, validando a disponibilidade do ambiente de desenvolvimento.

---

## 7. Implementação da System Call

### 7.1. Funcionamento da `get_proc_count()`

A chamada `get_proc_count()` tem como finalidade consultar a quantidade de processos registrados como ativos no Process Manager do MINIX 3.

O Process Manager mantém informações sobre os processos em uma estrutura denominada `mproc`.

A implementação percorre essa estrutura e verifica quais entradas apresentam a flag `IN_USE`.

Cada entrada que atende à condição é contabilizada.

Ao final, a função retorna o total encontrado.

### 7.2. Implementação no Process Manager

Arquivo original:

```text
/usr/src/minix/servers/pm/misc.c
```

Função implementada:

```c
/* Retorna a quantidade de processos registrados no PM */
int do_getproccount(void)
{
    int i;
    int count = 0;

    for (i = 0; i < NR_PROCS; i++) {
        if (mproc[i].mp_flags & IN_USE) {
            count++;
        }
    }

    return count;
}
```

**Explicação:**

1. A variável `count` é inicializada com zero.
2. O laço `for` percorre as posições da tabela `mproc`.
3. A expressão `mproc[i].mp_flags & IN_USE` verifica se a posição está ocupada.
4. Quando a condição é verdadeira, o contador é incrementado.
5. Ao final, a função retorna a quantidade contabilizada.

O critério utilizado nesta implementação é a presença da flag `IN_USE`. Isso representa as entradas ocupadas no PM e não necessariamente apenas processos que estão executando na CPU naquele instante.

### 7.3. Compilação do Process Manager

Após a inclusão da função no arquivo `misc.c`, foi realizada uma compilação local do Process Manager:

```sh
cd /usr/src/minix/servers/pm
make
```

O terminal apresentou:

```text
compile pm/misc.o
link pm/pm
```

A compilação foi concluída sem erros, confirmando que a implementação adicionada ao `misc.c` pôde ser compilada e vinculada ao executável do PM.

Essa validação não representa, isoladamente, o funcionamento completo da chamada, pois a integração com os demais componentes ainda é necessária.

### 7.4. Registro da chamada no MINIX

Para que a chamada possa ser utilizada por programas de usuário, serão necessárias alterações nos seguintes arquivos:

| Arquivo | Responsabilidade |
|---|---|
| `callnr.h` | Definir o identificador da nova chamada |
| `proto.h` | Declarar o protótipo da função |
| `table.c` | Associar o identificador à função do PM |
| `misc.c` | Implementar a lógica de contagem |
| `get_proc_count.c` | Criar a interface de acesso pela libc |
| `Makefile.inc` | Incluir o wrapper na compilação |
| `unistd.h` | Declarar a função acessível ao programa de usuário |

O identificador deve ser escolhido de acordo com os números disponíveis na versão utilizada do MINIX.

---

## 8. Arquitetura e Fluxo da System Call

O MINIX 3 utiliza uma arquitetura baseada em microkernel, na qual diferentes serviços do sistema operacional são executados em componentes separados.

A implementação proposta utiliza o Process Manager como responsável pela contagem.

O fluxo da chamada é:

```text
+-------------------------------+
| Programa de usuario           |
| test_proc_count.c             |
+-------------------------------+
               |
               v
+-------------------------------+
| Biblioteca C (libc)           |
| get_proc_count()              |
+-------------------------------+
               |
               v
+-------------------------------+
| Microkernel                   |
| Comunicacao IPC               |
+-------------------------------+
               |
               v
+-------------------------------+
| Process Manager (PM)          |
| do_getproccount()             |
| Consulta a tabela mproc       |
+-------------------------------+
               |
               v
+-------------------------------+
| Retorno da quantidade         |
| de processos ao programa      |
+-------------------------------+
```

### Descrição do fluxo

**1. Programa de usuário:** solicita a quantidade de processos por meio da função `get_proc_count()`.

**2. Biblioteca C:** disponibiliza a interface da chamada e encaminha a solicitação ao Process Manager.

**3. Microkernel:** fornece os mecanismos de comunicação entre o processo solicitante e o servidor do sistema, utilizando IPC.

**4. Process Manager:** identifica a operação solicitada e executa a função `do_getproccount()`.

**5. Contagem:** a função percorre a tabela `mproc`, verifica as flags e calcula o total.

**6. Retorno:** o resultado é devolvido ao programa de usuário, que poderá apresentá-lo no terminal.

Esse fluxo descreve a arquitetura pretendida para a chamada, cuja integração completa ainda precisa ser validada.

---

## 9. Programa de Teste em C

Foi desenvolvido o arquivo `test_proc_count.c`, responsável por testar o comportamento da chamada de sistema.

O programa realiza três consultas:

- Antes da criação de um processo filho.
- Durante a execução do processo filho.
- Após o encerramento do processo filho.

O processo adicional é criado utilizando a função `fork()`.

### Código do programa

```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    int inicial, com_filho, final;
    pid_t pid;

    printf("=== Teste get_proc_count() ===\n");

    inicial = get_proc_count();

    if (inicial < 0) {
        perror("Erro ao chamar get_proc_count");
        return EXIT_FAILURE;
    }

    printf("Processos antes: %d\n", inicial);

    pid = fork();

    if (pid < 0) {
        perror("Erro ao criar processo filho");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        sleep(2);
        exit(EXIT_SUCCESS);
    }

    com_filho = get_proc_count();
    printf("Processos com filho: %d\n", com_filho);

    wait(NULL);

    final = get_proc_count();
    printf("Processos depois: %d\n", final);

    return EXIT_SUCCESS;
}
```

### Funcionamento do teste

A primeira chamada obtém a quantidade inicial de processos.

Em seguida, `fork()` cria um processo filho, que permanece ativo por um curto período.

Enquanto o filho está em execução, o processo pai consulta novamente a quantidade de processos.

Após aguardar o encerramento do filho, o programa realiza a terceira consulta.

O objetivo é observar se a contagem acompanha as mudanças na quantidade de processos do sistema.

Como outros processos podem iniciar ou finalizar durante o teste, os valores não são necessariamente constantes entre execuções.

**Situação atual:** o programa foi desenvolvido e enviado ao GitHub. Sua compilação e execução completas dependem da integração da chamada com a libc e com a tabela de chamadas do Process Manager.

---

## 10. Como Compilar e Executar

Esta seção apresenta o procedimento previsto para executar o projeto depois que todos os componentes da chamada forem integrados.

### 10.1. Preparar os arquivos

Os arquivos modificados devem ser colocados nos caminhos correspondentes da árvore de código-fonte do MINIX.

Antes de substituir arquivos originais, recomenda-se criar cópias de segurança e utilizar um snapshot da máquina virtual.

### 10.2. Recompilar o sistema

Na árvore de código-fonte:

```sh
cd /usr/src
make build
```

Após uma compilação bem-sucedida, reinicie o sistema:

```sh
reboot
```

A imagem modificada deverá ser verificada para confirmar que o MINIX continua inicializando normalmente.

### 10.3. Compilar o programa de teste

Com a chamada integrada à libc e os componentes do sistema atualizados:

```sh
cc test_proc_count.c -o test_proc_count
```

### 10.4. Executar

```sh
./test_proc_count
```

O programa deverá apresentar a quantidade de processos antes, durante e depois da criação do processo filho.

**Observação:** esses procedimentos de integração e teste final ainda precisam ser executados e validados pela dupla.

---

## 11. Dificuldades Encontradas e Soluções

Durante a preparação do ambiente e a compilação do MINIX 3, foram encontradas algumas dificuldades técnicas.

### 11.1. Código-fonte ausente

**Problema:** após a instalação, a pasta `/usr/src` não estava disponível.

**Solução:** o código-fonte da versão 3.3.0 foi obtido pelo Windows, transferido para o MINIX usando SCP e extraído no diretório `/usr`.

Depois, a pasta foi organizada em `/usr/src`.

### 11.2. Falha no download utilizando Git

**Problema:** as tentativas de baixar o código-fonte diretamente pelo Git apresentaram erros de conexão e suporte ao protocolo HTTPS.

**Solução:** a dupla utilizou o download de um arquivo compactado com o código-fonte, transferindo-o posteriormente para a máquina virtual.

### 11.3. Dificuldades de comunicação com a máquina virtual

**Problema:** o terminal do MINIX não oferecia uma maneira prática de copiar e colar comandos extensos a partir do Windows.

**Solução:** foi configurado o servidor OpenSSH e o redirecionamento de portas NAT no VirtualBox.

Isso permitiu acessar o MINIX pelo PowerShell e realizar transferências de arquivos com SCP.

### 11.4. Falta do compilador Clang

**Problema:** durante a execução de `make build`, a compilação apresentou falha na geração do arquivo `libc/ucontextoffsets.h`.

Foi identificado que o comando `clang` não estava disponível no ambiente.

**Solução:** instalação do Clang utilizando:

```sh
pkgin install clang
```

Após a instalação, a compilação conseguiu avançar para outras etapas.

### 11.5. Falta do linker `ld`

**Problema:** a compilação parou no diretório `lib/csu`, apresentando erros durante a geração do arquivo `crt0.o`.

A análise detalhada mostrou:

```text
make: exec(ld) failed (No such file or directory)
```

**Solução:** foi instalado o pacote Binutils:

```sh
pkgin install binutils
```

A disponibilidade do linker foi verificada:

```sh
which ld
```

Resultado:

```text
/usr/pkg/bin/ld
```

Após essa correção, a compilação do componente `lib/csu` foi concluída sem erros.

### 11.6. Resultado da recompilação original

Com as ferramentas necessárias instaladas, o comando `make build` foi executado novamente.

Dessa vez, o processo terminou com sucesso, permitindo a geração da evidência de compilação original.

### 11.7. Desafios de integração

A implementação da função de contagem no Process Manager foi compilada com sucesso.

Entretanto, ainda é necessário concluir o registro da chamada e a integração com a libc para validar o funcionamento do programa de teste.

Os resultados finais serão documentados após essa etapa.

---

## 12. Divisão das Atividades

A implementação foi organizada para permitir a participação técnica dos dois integrantes.

### Rafael Rocha

- Configuração e validação do ambiente MINIX.
- Transferência e organização do código-fonte.
- Compilação original do sistema operacional.
- Implementação da função `do_getproccount()` no Process Manager.
- Desenvolvimento do programa de teste em C.
- Registro das evidências de compilação.
- Documentação de dificuldades, correções e testes.

### Maria Clara

- Criação e organização do repositório GitHub.
- Registro da nova System Call nos cabeçalhos do sistema.
- Integração da chamada na tabela de despacho do Process Manager.
- Desenvolvimento da interface de acesso na libc.
- Atualização dos arquivos necessários à compilação.
- Documentação do fluxo da chamada e das instruções de execução.

### Atividades conjuntas

- Integração dos arquivos.
- Recompilação do sistema modificado.
- Verificação da inicialização do MINIX.
- Execução do programa de teste.
- Análise dos resultados.
- Revisão da documentação final.

O desenvolvimento é registrado por meio de commits individuais no GitHub, permitindo acompanhar a contribuição de cada integrante.

---

## 13. Estado Atual do Projeto

| Atividade | Estado |
|---|---|
| Instalação do MINIX 3.3.0 | Concluída |
| Configuração do ambiente de desenvolvimento | Concluída |
| Transferência do código-fonte | Concluída |
| Compilação original com `make build` | Concluída |
| Evidência da compilação original | Concluída |
| Implementação de `do_getproccount()` | Concluída |
| Compilação isolada do Process Manager | Concluída |
| Desenvolvimento de `test_proc_count.c` | Concluído |
| Registro completo da System Call | Pendente |
| Integração com a libc | Pendente |
| Compilação e inicialização do sistema modificado | Pendente |
| Teste funcional da System Call | Pendente |
| Relatório final com resultados dos testes | Pendente |

---

## 14. Considerações Finais

O desenvolvimento deste trabalho permitiu estudar na prática a organização do MINIX 3 e compreender melhor como seus componentes interagem.

A preparação do ambiente envolveu a instalação do sistema operacional, configuração da máquina virtual, transferência de arquivos, instalação de ferramentas de desenvolvimento e recompilação do código-fonte original.

A implementação da função `do_getproccount()` também possibilitou explorar a estrutura de gerenciamento de processos do MINIX e sua tabela `mproc`.

Até o momento, a compilação original do sistema e a compilação isolada do Process Manager foram concluídas com sucesso.

A etapa seguinte consiste em integrar a chamada aos demais componentes do sistema e executar o programa de teste, verificando seu comportamento em situações com diferentes quantidades de processos.

O projeto demonstra a importância da comunicação entre os componentes de um sistema operacional, do gerenciamento de processos, do controle de versão e da documentação técnica no desenvolvimento de software de sistemas.

---

**Projeto acadêmico desenvolvido por Rafael Rocha e Maria Clara para a disciplina de Sistemas Operacionais.**
