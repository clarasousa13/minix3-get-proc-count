# MINIX 3 — Implementação da System Call `get_proc_count()`

## 1. Sobre o Projeto

Este projeto foi desenvolvido para a disciplina de **Sistemas Operacionais**, com o objetivo de explorar a arquitetura de microkernel do MINIX 3 por meio da implementação de uma nova chamada de sistema (*System Call*).

A chamada desenvolvida, denominada `get_proc_count()`, tem como finalidade retornar a quantidade de processos registrados como ativos no sistema operacional.

O trabalho envolve modificações no Process Manager (PM), integração com a biblioteca C (`libc`), desenvolvimento de um programa de teste em linguagem C e recompilação do sistema operacional.

### Integrantes

- **Rafael Rocha**
- **Maria Clara**

### Informações do projeto

| Informação | Descrição |
|---|---|
| Disciplina | Sistemas Operacionais |
| Sistema operacional | MINIX 3 (3.3.0 / 3.4.0) |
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
- Criar uma interface para a chamada por meio da `libc`.
- Desenvolver um programa em C para testar seu funcionamento.
- Documentar a implementação, os testes e as dificuldades encontradas.
- Versionar o desenvolvimento utilizando Git e GitHub.

---

## 3. Tecnologias e Ferramentas

**MINIX 3:** sistema operacional utilizado para estudar e modificar componentes de sua arquitetura baseada em microkernel.

**Linguagem C:** utilizada para implementar a chamada no Process Manager, o wrapper na `libc` e desenvolver o programa de teste.

**Oracle VirtualBox:** responsável pela execução do MINIX em uma máquina virtual, sem necessidade de substituir o sistema operacional principal.

**Git e GitHub:** utilizados no controle de versão, organização dos arquivos e registro das contribuições da dupla.

**OpenSSH e SCP:** utilizados para estabelecer a comunicação entre o Windows e a máquina virtual e transferir arquivos.

**Clang e Binutils:** ferramentas instaladas no MINIX para permitir a compilação dos componentes do sistema.

---

## 4. Estrutura do Repositório

Apenas os arquivos criados ou modificados em relação ao código-fonte original do MINIX são versionados neste repositório:

```text
minix3-get-proc-count/
├── README.md
├── .gitignore
├── docs/
│   └── images/
│       ├── 01_kernel_original_compilado.png.jpeg
│       └── 02_teste_get_proc_count.jpg        # Evidência da execução do teste final
├── minix_modifications/
│   ├── include/
│   │   └── unistd.h                           # Assinatura pública int get_proc_count(void);
│   └── minix/
│       ├── include/minix/
│       │   └── callnr.h                       # Definição de PM_GETPROCCOUNT e NR_PM_CALLS
│       ├── lib/libc/sys/
│       │   ├── get_proc_count.c               # Wrapper da syscall na libc
│       │   └── Makefile.inc                   # Inclusão de get_proc_count.c no build da libc
│       └── servers/pm/
│           ├── proto.h                        # Protótipo int do_getproccount(void);
│           ├── table.c                        # Registro de CALL(PM_GETPROCCOUNT) em call_vec
│           └── misc.c                         # Implementação de do_getproccount()
└── user_program/
    └── test_proc_count.c                      # Programa de teste em C (User Space)
```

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

A instalação foi realizada a partir da imagem ISO do MINIX 3. Após finalizar a instalação, a ISO foi removida da unidade óptica virtual para permitir a inicialização pelo disco instalado.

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

### 5.3. Comunicação via SSH e SCP

Com o OpenSSH instalado na VM e o redirecionamento de portas NAT configurado no VirtualBox (porta hospedeiro `2222` → porta convidado `22`), o acesso remoto a partir do Windows é feito via:

```powershell
ssh -p 2222 root@127.0.0.1
```

Para enviar o código-fonte compactado do Windows para o MINIX, foi utilizado o SCP:

```powershell
scp -O -P 2222 "C:\Users\USUARIO\Downloads\minix-3.3.0.tar.gz" root@127.0.0.1:/usr/
```

O endereço `127.0.0.1` representa o próprio computador Windows, enquanto o redirecionamento de portas do VirtualBox encaminha a conexão para o MINIX. Essa configuração foi utilizada exclusivamente no ambiente local de desenvolvimento.

---

## 6. Código-fonte e Compilação Original

O código-fonte do MINIX foi obtido pelo GitHub e transferido para a máquina virtual. Após a transferência, o arquivo foi extraído e organizado em `/usr/src`:

```sh
cd /usr
tar -xzvf minix-3.3.0.tar.gz
mv /usr/minix-3.3.0 /usr/src
```

Foram verificados os diretórios principais (`minix/`, `include/`, `lib/` e `releasetools/`).

### 6.1. Compilação do sistema original

Antes de modificar os componentes do MINIX, foi realizada a recompilação original:

```sh
cd /usr/src
make build
```

Após a instalação das dependências necessárias e a resolução dos problemas encontrados, o processo foi finalizado com sucesso:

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

A chamada `get_proc_count()` consulta a quantidade de processos registrados como ativos no Process Manager do MINIX 3. O Process Manager mantém informações sobre os processos na tabela global `mproc[NR_PROCS]`. A implementação percorre essa estrutura, verifica quais entradas apresentam a flag `IN_USE` ativa em `mp_flags` e retorna o total encontrado.

### 7.2. Implementação no Process Manager (`misc.c`)

Arquivo: `/usr/src/minix/servers/pm/misc.c`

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
2. O laço `for` percorre todas as posições da tabela `mproc` (`0` até `NR_PROCS - 1`).
3. A expressão `mproc[i].mp_flags & IN_USE` verifica se o slot está ocupado por um processo ativo.
4. Quando a condição é verdadeira, o contador é incrementado.
5. Ao final, a função retorna o total contabilizado (empacotado pelo loop principal do PM como resposta IPC ao chamador).

### 7.3. Compilação isolada do Process Manager

Após a inclusão da função no arquivo `misc.c`, foi realizada uma compilação local do Process Manager:

```sh
cd /usr/src/minix/servers/pm
make
```

O terminal apresentou `compile pm/misc.o` e `link pm/pm`, concluindo sem erros.

### 7.4. Registro da chamada no PM e Wrapper na `libc`

Os arquivos modificados/criados para registrar e expor a syscall no MINIX são:

| Arquivo | Alteração Realizada |
|---|---|
| `minix/include/minix/callnr.h` | Definição de `#define PM_GETPROCCOUNT (PM_BASE + 48)` e incremento de `NR_PM_CALLS` para `49` |
| `minix/servers/pm/proto.h` | Declaração do protótipo `int do_getproccount(void);` na seção `/* misc.c */` |
| `minix/servers/pm/table.c` | Registro da entrada `CALL(PM_GETPROCCOUNT) = do_getproccount` em `call_vec[NR_PM_CALLS]` |
| `minix/servers/pm/misc.c` | Implementação da função `do_getproccount(void)` |
| `include/unistd.h` | Declaração pública `int get_proc_count(void);` antes de `__END_DECLS` |
| `minix/lib/libc/sys/get_proc_count.c` | Wrapper em C que inicializa `message m;` com `memset` e invoca `_syscall(PM_PROC_NR, PM_GETPROCCOUNT, &m)` |
| `minix/lib/libc/sys/Makefile.inc` | Inclusão de `get_proc_count.c` na lista `SRCS+=` da `libc` |

---

## 8. Arquitetura e Fluxo da System Call

O MINIX 3 utiliza uma arquitetura baseada em **microkernel**, na qual serviços tradicionais do sistema operacional — como o gerenciamento de processos — rodam como servidores isolados no *User Space* e se comunicam por troca de mensagens (**IPC — Inter-Process Communication**).

```text
+-----------------------------------------------+
| User Space (test_proc_count.c)                |
| chama get_proc_count()                        |
+-----------------------------------------------+
                       |
                       v
+-----------------------------------------------+
| Biblioteca C (libc/sys/get_proc_count.c)      |
| inicializa message m com memset()             |
| invoca _syscall(PM_PROC_NR, PM_GETPROCCOUNT)  |
+-----------------------------------------------+
                       |
                       v
+-----------------------------------------------+
| Microkernel (Trap / IPC)                      |
| interrupcao de software + roteamento da       |
| mensagem IPC ao servidor PM (PM_PROC_NR)      |
+-----------------------------------------------+
                       |
                       v
+-----------------------------------------------+
| Process Manager (servers/pm)                  |
| table.c: despacha call_vec[PM_GETPROCCOUNT]   |
| misc.c: executa do_getproccount()             |
| percorre mproc[NR_PROCS] contando IN_USE      |
+-----------------------------------------------+
                       |
                       v
+-----------------------------------------------+
| Retorno ao User Space                         |
| PM envia resposta IPC -> _syscall() devolve   |
| o total inteiro ao programa de teste          |
+-----------------------------------------------+
```

### Descrição por camada

1. **User Space (`user_program/test_proc_count.c`):** inclui `<unistd.h>` e chama `get_proc_count()` como uma função nativa C, sem manipular diretamente estruturas IPC.
2. **Biblioteca C (`libc/sys/get_proc_count.c` e `include/unistd.h`):** expõe o protótipo `int get_proc_count(void);`, monta e zera `message m` via `memset(&m, 0, sizeof(m))` e executa `_syscall(PM_PROC_NR, PM_GETPROCCOUNT, &m)`.
3. **Microkernel (IPC):** realiza o *trap* (interrupção de software) e roteia a mensagem com segurança do processo chamador até o endpoint do Process Manager (`PM_PROC_NR`), mantendo o chamador bloqueado até a resposta.
4. **Process Manager (`table.c` → `misc.c`):** o loop principal do PM consulta o vetor `call_vec[NR_PM_CALLS]` usando `PM_GETPROCCOUNT`, invoca `do_getproccount()` em `misc.c` e percorre `mproc[NR_PROCS]` contabilizando entradas com `mp_flags & IN_USE`.
5. **Retorno ao User Space:** o inteiro retornado por `do_getproccount()` é enviado na mensagem de resposta IPC pelo PM, desempacotado por `_syscall()` e devolvido ao `printf()` do programa de teste.

---

## 9. Programa de Teste em C

Foi desenvolvido o arquivo `user_program/test_proc_count.c`, que realiza três consultas à syscall `get_proc_count()`:
- Antes da criação de um processo filho;
- Durante a execução do processo filho criado com `fork()`;
- Após o encerramento do processo filho (`wait(NULL)`).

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

---

## 10. Como Compilar e Executar

### 10.1. Copiar os arquivos modificados para `/usr/src` na VM

Recomenda-se criar um snapshot da máquina virtual antes de substituir os arquivos originais. A partir da raiz deste repositório no host (com SSH/SCP na porta `2222`):

```bash
scp -O -P 2222 minix_modifications/minix/include/minix/callnr.h root@127.0.0.1:/usr/src/minix/include/minix/callnr.h
scp -O -P 2222 minix_modifications/minix/servers/pm/proto.h root@127.0.0.1:/usr/src/minix/servers/pm/proto.h
scp -O -P 2222 minix_modifications/minix/servers/pm/table.c root@127.0.0.1:/usr/src/minix/servers/pm/table.c
scp -O -P 2222 minix_modifications/minix/servers/pm/misc.c root@127.0.0.1:/usr/src/minix/servers/pm/misc.c
scp -O -P 2222 minix_modifications/include/unistd.h root@127.0.0.1:/usr/src/include/unistd.h
scp -O -P 2222 minix_modifications/minix/lib/libc/sys/get_proc_count.c root@127.0.0.1:/usr/src/minix/lib/libc/sys/get_proc_count.c
scp -O -P 2222 minix_modifications/minix/lib/libc/sys/Makefile.inc root@127.0.0.1:/usr/src/minix/lib/libc/sys/Makefile.inc
scp -O -P 2222 user_program/test_proc_count.c root@127.0.0.1:/root/test_proc_count.c
```

### 10.2. Recompilar os componentes modificados (ordem exata)

Dentro da VM do MINIX (como `root`), execute os comandos na ordem abaixo:

```sh
# 1. Atualizar os headers do sistema em /usr/include
cd /usr/src
make includes

# 2. Recompilar e instalar a libc com o wrapper get_proc_count()
cd /usr/src/lib/libc
make
make install

# 3. Recompilar e instalar o Process Manager (PM)
cd /usr/src/minix/servers/pm
make
make install

# 4. Gerar e instalar a nova imagem de boot do MINIX
cd /usr/src/releasetools
make hdboot

# 5. Reiniciar a VM no novo kernel
reboot
```

*(Alternativamente, é possível realizar o build completo com `cd /usr/src && make build` seguido de `reboot`.)*

### 10.3. Compilar e executar o programa de teste

Após reiniciar no novo kernel (**selecionando a opção `2` — `Start latest MINIX 3` no menu de boot**):

```sh
cd /root
cc test_proc_count.c -o test_proc_count
./test_proc_count
```

### 10.4. Evidência da Execução do Teste

O teste validou o funcionamento completo da syscall `get_proc_count()`, registrando `42` processos ativos antes do `fork()`, `43` enquanto o processo filho estava em execução (`sleep(2)`) e `42` novamente após o encerramento do filho (`wait(NULL)`):

```text
# /root/test_proc_count
=== Teste get_proc_count() ===
Processos antes: 42
Processos com filho: 43
Processos depois: 42
```

![Execução do teste da syscall get_proc_count()](docs/images/02_teste_get_proc_count.jpg)

---

## 11. Dificuldades Encontradas e Soluções

Durante a preparação do ambiente e a compilação do MINIX 3, foram encontradas algumas dificuldades técnicas:

### 11.1. Código-fonte ausente

**Problema:** após a instalação, a pasta `/usr/src` não estava disponível.

**Solução:** o código-fonte foi obtido pelo Windows via GitHub, transferido para o MINIX usando SCP e extraído em `/usr/src`.

### 11.2. Falha no download utilizando Git dentro do MINIX

**Problema:** as tentativas de baixar o código-fonte diretamente pelo Git dentro do MINIX apresentaram erros de conexão (`git://git.minix3.org/minix` indisponível e falta de suporte moderno a TLS/HTTPS no `git-base` antigo).

**Solução:** a dupla utilizou o download do código-fonte pelo Windows e transferiu os arquivos para a máquina virtual via SCP.

### 11.3. Dificuldades de comunicação com a máquina virtual

**Problema:** o terminal do MINIX não oferecia uma maneira prática de copiar e colar comandos extensos a partir do Windows, e o redirecionamento de portas NAT no VirtualBox precisava do IP do convidado (`10.0.2.15`) e do serviço `sshd` ativo sem estado salvo (`SaveState`).

**Solução:** foi configurado o servidor OpenSSH no MINIX e o redirecionamento de portas NAT (`127.0.0.1:2222 -> 10.0.2.15:22`) no VirtualBox, permitindo acesso SSH e transferências com `scp -O -P 2222`.

### 11.4. Falta do compilador Clang

**Problema:** durante a execução de `make build`, a compilação apresentou falha na geração do arquivo `libc/ucontextoffsets.h` por ausência do `clang`.

**Solução:** instalação do Clang via `pkgin install clang`.

### 11.5. Falta do linker `ld`

**Problema:** a compilação parou no diretório `lib/csu`, apresentando `make: exec(ld) failed (No such file or directory)` durante a geração de `crt0.o`.

**Solução:** instalação do pacote Binutils via `pkgin install binutils` (verificado com `which ld` → `/usr/pkg/bin/ld`).

### 11.6. Resultado da recompilação original

Com as ferramentas necessárias instaladas, o comando `make build` foi executado novamente e finalizado com sucesso, gerando a evidência de compilação original.

### 11.7. Erro `Function not implemented` (`ENOSYS`) após `make hdboot`

**Problema:** mesmo após compilar `libc`, `pm` e executar `make hdboot` sem erros (confirmando `do_getproccount` na tabela `call_vec` via `nm` e `objdump`), a execução de `/root/test_proc_count` retornava `Erro ao chamar get_proc_count: Function not implemented`.

**Solução:** o `make hdboot` instala a nova imagem em `/boot/minix/3.3.0r1` (`minix_latest`), enquanto o boot automático padrão (opção `1`) continuava carregando o kernel original (`minix_default`). Selecionando a **opção `2` (`Start latest MINIX 3`)** no menu de boot após o `reboot`, o novo Process Manager foi carregado e a syscall funcionou imediatamente (`42 → 43 → 42`).

---

## 12. Divisão das Atividades

### Rafael Rocha

- Configuração e validação do ambiente MINIX.
- Transferência e organização do código-fonte.
- Compilação original do sistema operacional e registro da evidência.
- Implementação da função `do_getproccount()` no Process Manager (`misc.c`).
- Desenvolvimento do programa de teste em C (`test_proc_count.c`).
- Documentação de dificuldades, correções e testes.

### Maria Clara

- Criação e organização do repositório GitHub e `.gitignore`.
- Registro da nova System Call no Process Manager (`callnr.h`, `proto.h`, `table.c`).
- Desenvolvimento da interface de acesso na `libc` (`unistd.h`, `get_proc_count.c`, `Makefile.inc`).
- Documentação da arquitetura/fluxo da chamada e do guia de compilação e execução.

### Atividades conjuntas

- Integração dos arquivos no repositório oficial.
- Recompilação do sistema modificado na VM e validação do boot.
- Execução do programa de teste e registro da evidência final (`02_teste_get_proc_count.png`).

---

## 13. Estado Atual do Projeto

| Atividade | Estado |
|---|---|
| Instalação do MINIX 3 e configuração do ambiente | Concluída |
| Compilação original com `make build` e evidência | Concluída |
| Implementação de `do_getproccount()` em `misc.c` | Concluída |
| Registro completo da System Call (`callnr.h`, `proto.h`, `table.c`) | Concluída |
| Integração com a `libc` (`unistd.h`, `get_proc_count.c`, `Makefile.inc`) | Concluída |
| Desenvolvimento de `test_proc_count.c` | Concluído |
| Recompilação e inicialização do sistema modificado na VM | Concluída |
| Teste funcional da System Call e evidência final (`02_teste_get_proc_count.jpg`) | Concluída |

---

## 14. Considerações Finais

O desenvolvimento deste trabalho permitiu estudar na prática a organização do MINIX 3 e compreender como seus componentes interagem na arquitetura microkernel. Todos os arquivos da syscall — no Process Manager (`callnr.h`, `proto.h`, `table.c`, `misc.c`), na `libc` (`unistd.h`, `get_proc_count.c`, `Makefile.inc`) e no programa de teste (`test_proc_count.c`) — foram integrados, recompilados e validados com sucesso na VM, confirmando o incremento e decremento exatos da contagem de processos ativos (`42 → 43 → 42`).

---

**Projeto acadêmico desenvolvido por Rafael Rocha e Maria Clara para a disciplina de Sistemas Operacionais.**
