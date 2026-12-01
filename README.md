# MINIX 3 — Implementação da System Call `get_proc_count()`

## Identificação do Projeto

- **Disciplina:** Sistemas Operacionais
- **Dupla:** Rafael Rocha e Maria Clara
- **System Call implementada:** `get_proc_count()`
- **Objetivo:** Compreender a arquitetura de um sistema operacional baseado em microkernel (MINIX 3) adicionando uma chamada de sistema nativa responsável por retornar o número total de processos ativos no sistema e consumindo-a através de um programa em C no *User Space*.

---

## Estrutura do Repositório

Apenas os arquivos criados ou modificados em relação ao código-fonte original do MINIX são versionados neste repositório:

```text
minix3-get-proc-count/
├── README.md
├── .gitignore
├── docs/
│   └── images/
│       ├── 01_kernel_original_compilado.png   # (Evidência da compilação original)
│       └── 02_teste_get_proc_count.png        # (Evidência da execução do teste)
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

## Evidência do Ambiente (Compilação do Kernel Original)

> *Seção reservada para a Parte 2 (Rafael Rocha): inserir screenshot `docs/images/01_kernel_original_compilado.png` comprovando a compilação do kernel original na VM.*

---

## Arquitetura e Fluxo da System Call

O MINIX 3 adota uma arquitetura **microkernel**, na qual serviços tradicionais do sistema operacional — como o gerenciamento de processos — rodam como servidores isolados no *User Space* e se comunicam por troca de mensagens (**IPC — Inter-Process Communication**).

O caminho completo percorrido quando um programa invoca `get_proc_count()` atravessa cinco etapas principais:

```text
User Space (test_proc_count.c)
        │  chama get_proc_count()
        ▼
Biblioteca C (libc/sys/get_proc_count.c)
        │  monta message m zerada e chama _syscall(PM_PROC_NR, PM_GETPROCCOUNT, &m)
        ▼
Microkernel (IPC / Trap)
        │  interrupção de software + roteamento seguro da mensagem para o servidor PM
        ▼
Process Manager (servers/pm: table.c → misc.c)
        │  despacha via call_vec[PM_GETPROCCOUNT] → executa do_getproccount()
        │  percorre mproc[NR_PROCS] contando slots com flag IN_USE
        ▼
Retorno ao User Space
        │  PM devolve o inteiro na mensagem de resposta IPC → _syscall() retorna o total
```

### Detalhamento por Camada

1. **User Space (`user_program/test_proc_count.c`):**
   - Inclui `<unistd.h>` e chama `get_proc_count()` como qualquer chamada POSIX padrão, sem precisar manipular diretamente detalhes de IPC ou números de syscall.
2. **Biblioteca C (`minix/lib/libc/sys/get_proc_count.c` e `include/unistd.h`):**
   - O cabeçalho `unistd.h` expõe a assinatura `int get_proc_count(void);`.
   - A função wrapper em `get_proc_count.c` declara uma estrutura `message m;`, inicializa-a com `memset(&m, 0, sizeof(m));` e chama `_syscall(PM_PROC_NR, PM_GETPROCCOUNT, &m);`.
   - O arquivo `Makefile.inc` inclui `get_proc_count.c` na variável `SRCS+=` para que o objeto seja compilado e empacotado na `libc`.
3. **Microkernel (IPC):**
   - `_syscall()` dispara a chamada ao microkernel, que executa a troca de contexto e entrega a mensagem IPC ao endpoint do **Process Manager (`PM_PROC_NR`)**, bloqueando o chamador até a resposta.
4. **Process Manager (`minix/include/minix/callnr.h`, `servers/pm/proto.h`, `servers/pm/table.c`, `servers/pm/misc.c`):**
   - `callnr.h` define o identificador numérico `#define PM_GETPROCCOUNT (PM_BASE + 48)` e atualiza `NR_PM_CALLS` para `49`.
   - `proto.h` declara o protótipo `int do_getproccount(void);` na seção de `misc.c`.
   - `table.c` mapeia o número da syscall para sua rotina tratadora no vetor de despacho `call_vec[NR_PM_CALLS]` por meio de `CALL(PM_GETPROCCOUNT) = do_getproccount`.
   - O loop principal do PM recebe a mensagem, consulta `call_vec[PM_GETPROCCOUNT]` e executa `do_getproccount()` em `misc.c`, que percorre a tabela global de processos `mproc[NR_PROCS]` contabilizando todas as entradas cujo campo `mp_flags` possui a flag `IN_USE` ativa.
5. **Retorno ao User Space:**
   - O valor inteiro retornado por `do_getproccount()` (quando `>= 0`) é empacotado pelo PM na mensagem de resposta IPC.
   - O microkernel entrega a resposta de volta ao processo chamador, `_syscall()` desempacota o resultado e o entrega diretamente ao programa de teste.

---

## Como Compilar e Executar

### Pré-requisitos
- VM com MINIX 3 instalada e código-fonte presente em `/usr/src`.
- Acesso à VM via terminal ou SSH/SCP (por exemplo, redirecionamento NAT na porta `2222`).

### 1. Copiar os arquivos modificados para `/usr/src` na VM

A partir da raiz deste repositório no host (via `scp` com porta `2222`):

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

*(Caso já esteja com os arquivos dentro da VM, basta copiá-los com `cp` mantendo a mesma estrutura relativa sob `/usr/src`.)*

### 2. Recompilar Headers, `libc`, Process Manager e Imagem de Boot

Dentro da VM do MINIX (como `root`), execute os comandos **nesta ordem exata**:

```sh
# 1. Atualizar os headers do sistema em /usr/include
cd /usr/src
make includes

# 2. Recompilar e instalar a libc com o wrapper get_proc_count()
cd /usr/src/lib/libc
make
make install

# 3. Recompilar e instalar o servidor Process Manager (PM)
cd /usr/src/minix/servers/pm
make
make install

# 4. Gerar e instalar a nova imagem de boot do MINIX
cd /usr/src/releasetools
make hdboot

# 5. Reiniciar a VM para carregar o novo kernel e servidores
reboot
```

### 3. Compilar e Executar o Programa de Teste (User Space)

Após o boot no novo kernel, compile e execute o programa de teste:

```sh
cd /root
cc test_proc_count.c -o test_proc_count
./test_proc_count
```

---

## Resultados dos Testes e Desafios Encontrados

> *Seção reservada para a Parte 2 (Rafael Rocha): adicionar screenshot `docs/images/02_teste_get_proc_count.png`, explicação do teste com `fork()`, comparação com `ps` e relato dos desafios enfrentados e soluções.*
