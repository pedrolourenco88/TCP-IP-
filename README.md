# Sistema Supervisório TCP em Qt (QtSupervisory)

Sistema cliente-servidor desenvolvido em **C++** com o framework **Qt** para a disciplina de Programação Avançada (**DCA3303**). O projeto simula um ambiente supervisório de aquisição e monitoramento de dados em tempo real via protocolo TCP, composto por um servidor central, um cliente produtor de dados e um cliente consumidor com visualização gráfica.

---

## Arquitetura do Sistema

O projeto é dividido em três módulos independentes que se comunicam através da porta TCP `1234`:

1. **`QtTcpServer` (Servidor):** Recebe e armazena séries temporais enviadas pelos clientes produtores, indexadas pelo endereço IP de origem, e responde às requisições de listagem e consulta dos clientes consumidores.
2. **`QtTcpClientProducer` (Cliente Produtor):** Conecta-se ao servidor, gera valores aleatórios dentro de uma faixa configurável (`Min` e `Max`) em intervalos periódicos definidos pelo usuário (`Timing`) e exibe o log de transmissão em tempo real.
3. **`QtTcpClientConsumer` (Cliente Consumidor):** Conecta-se ao servidor, lista os IPs dos produtores ativos, coleta periodicamente os últimos dados armazenados do produtor selecionado e renderiza a evolução temporal em um componente gráfico customizado (`Plotter`).

---

## Destaques Técnicos da Implementação

* **Comunicação Assíncrona (Não-Bloqueante):** Toda a camada de rede opera orientada a eventos (`QTcpSocket::connected`, `disconnected`, `readyRead` e `errorOccurred`), evitando chamadas bloqueantes (como `waitForConnected` ou `waitForReadyRead`) na *thread* principal e garantindo que a interface gráfica permaneça responsiva mesmo sob latência de rede.
* **Temporização com `QTimer`:** Tanto o envio de dados no Produtor quanto a coleta no Consumidor são gerenciados por temporizadores integrados ao *Event Loop* do Qt.
* **Parsing Seguro de Fluxo TCP:** A leitura de respostas no Consumidor utiliza `socket->canReadLine()` e validação explícita de conversão numérica, prevenindo falhas causadas por fragmentação de pacotes TCP.
* **Renderização Gráfica Customizada (`Plotter`):**
  * Sobrescrita do método `paintEvent` utilizando `QPainter` com filtro de suavização (`QPainter::Antialiasing`).
  * Armazenamento em `std::map<qint64, float>`, assegurando ordenação cronológica automática e eliminação de amostras duplicadas provenientes de lotes sobrepostos.
  * Janela deslizante limitada às últimas **30 amostras** e auto-escalonamento dinâmico nos eixos X (tempo) e Y (valor).

---

## Protocolo de Comunicação

A comunicação entre clientes e servidor segue comandos baseados em texto terminados em `\r\n`:

| Comando | Origem | Descrição |
| :--- | :--- | :--- |
| `set <timestamp> <valor>` | Produtor | Envia um dado numérico acompanhado do *timestamp* em milissegundos (`epoch`). |
| `list` | Consumidor | Solicita a lista de endereços IP de produtores com dados registrados no servidor. |
| `get <ip> <quantidade>` | Consumidor | Solicita as últimas `<quantidade>` amostras armazenadas para o `<ip>` especificado. |

---

## Pré-requisitos

* **Qt 6** (ou Qt 5.15+) com módulo `network` habilitado.
* **Qt Creator** e compilador C++ compatível (MinGW 64-bit, GCC ou Clang).

---

## Como Compilar e Executar

### 1. Compilação
Abra separadamente os arquivos `.pro` de cada módulo no Qt Creator:
* `QtTcpServer/QtTcpServer.pro`
* `QtTcpClientProducer/QtTcpClientProducer.pro`
* `QtTcpClientConsumer/QtTcpClientConsumer.pro`

Certifique-se de que o módulo `network` esteja presente no `.pro` dos clientes (`QT += core gui network`), execute **Run qmake** e compile os três projetos.

### 2. Ordem de Execução
Por se tratar de uma arquitetura cliente-servidor, respeite a seguinte ordem ao testar localmente:

1. **Inicie o `QtTcpServer`:** O servidor passará a escutar conexões na porta `1234`.
2. **Inicie o `QtTcpClientProducer`:**
   * Informe o IP do servidor (ex.: `127.0.0.1`) e clique em **Connect**.
   * Ajuste os sliders de **Min**, **Max** e **Timing(s)**.
   * Clique em **Start** para iniciar o envio periódico de dados (clique em **Stop** para interromper).
3. **Inicie o `QtTcpClientConsumer`:**
   * Informe o IP do servidor (`127.0.0.1`) e clique em **Connect**.
   * Clique em **Update** para listar os produtores ativos.
   * Selecione o IP desejado na lista, ajuste o intervalo de coleta no slider **Timing** e clique em **Start** para visualizar o gráfico em tempo real.

---

## Estrutura de Pastas

```text
.
├── QtTcpServer/           # Código-fonte do servidor TCP
├── QtTcpClientProducer/   # Código-fonte do cliente produtor de dados
├── QtTcpClientConsumer/   # Código-fonte do cliente consumidor e classe Plotter
└── README.md              # Documentação do projeto
```

---

