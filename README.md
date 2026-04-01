# 🚀 NUCLEO-V | Virtual File System Shell

![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Data Structures](https://img.shields.io/badge/Logic-Bitmaps_%26_Trees-orange?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Finalizado-success?style=for-the-badge)

O **Nucleo-V** é um simulador de núcleo de sistema operacional focado no gerenciamento de arquivos em baixo nível. Ele emula a hierarquia de diretórios e a persistência em blocos de memória, utilizando estruturas de dados clássicas para gerenciar o espaço em disco virtual.

---

## 🏗️ Arquitetura do Sistema

O projeto simula a camada de abstração de um sistema de arquivos real (VFS), operando com três conceitos fundamentais:

1.  **N-Ary Tree:** Representa a hierarquia de pastas e arquivos. Cada "Nó" conhece seu pai, seu primeiro filho e seu irmão lateral.
2.  **Bitmap (Mapa de Bits):** Gerenciamento de memória física simulada. Cada bit representa um bloco de 256 bytes no "disco".
3.  **Shell Interface:** Um interpretador de comandos com suporte a cores ANSI para facilitar a navegação.



---

## 📊 Fluxograma de Operação

O diagrama abaixo descreve a lógica de processamento de comandos e alocação de recursos do sistema:

```mermaid
graph TD
    Start((Início)) --> Init[Inicializa Raiz '/' e Bitmap]
    Init --> Menu{Aguardando Comando}
    
    Menu -->|Criar Arquivo| CheckDisk[Busca Bloco Livre no Bitmap]
    CheckDisk --> IsFull{Disco Cheio?}
    IsFull -->|Não| Allocate[Ativa Bit + Cria Nó na Árvore]
    IsFull -->|Sim| Error[Aviso: Disco Cheio]
    
    Menu -->|Criar Pasta| NewFolder[Cria Nó Tipo_PASTA]
    NewFolder --> TreeInsert[Insere na Árvore de Diretórios]
    
    Menu -->|Escrever/Ler| Search[Busca Nó na Árvore]
    Search --> DiskAccess[Acessa Bloco no Array de Disco]
    
    Allocate --> Menu
    Error --> Menu
    TreeInsert --> Menu
    DiskAccess --> Menu
    Menu -->|Sair| End((Fim))
```
##🛠️ Detalhes Técnicos
Gerenciamento de Memória (Bitmap)
Diferente de uma lista simples, o Nucleo-V utiliza aritmética de bits para economizar espaço e garantir a integridade dos dados, impedindo que arquivos se sobreponham.

Blocos: 128 unidades de 256 bytes cada.

Eficiência: Uso de operadores bitwise (>> e |) para leitura e escrita ultra-rápida no mapa de ocupação.

---

## ✨ Funcionalidades Principais
📂 Navegação Dinâmica: Movimentação fluida entre diretórios usando os comandos entrar <nome> ou entrar ...

📝 Edição de Blocos: Capacidade de escrita e leitura de dados diretamente nos setores do disco simulado.

🎨 Feedback Visual: Interface terminal colorida que diferencia metadados de conteúdo real.

💾 Análise de Hardware: Comando mapa para diagnóstico visual da fragmentação e ocupação do disco em tempo real.

## 👨‍💻 Autor
Márcio Mateus Estudante de Análise e Desenvolvimento de Sistemas

"Simplicidade é o último grau de sofisticação."
