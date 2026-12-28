# Moneta

Plugin em COBOL para a [Iris](https://github.com/KillovSky/Iris) 2.0. Roda em um processo separado, recebe as mensagens por Socket.IO e usa os recursos da Iris pela API REST.

## Requisitos

- GnuCOBOL 3.1 ou superior e um compilador C (`sudo apt install gnucobol gcc` no Debian/Ubuntu).
- `curl` no `PATH`, usado apenas na verificação de versão.
- Iris 2.0 em execução, com o plugin `iris/terminal` ativo (porta HTTP 3000 por padrão).

## Uso

1. Em `settings/config.json`, preencha `commands.owners` com o seu número (DDI e DDD, só dígitos).
2. Informe a `secretKey` da Iris em `IRIS_PASSWORD`. Se o usuário não for `User`, defina `IRIS_USERNAME`.
3. Dentro desta pasta:

```bash
export IRIS_PASSWORD='sua-senha'
./build.sh && ./moneta
```

Envie `!cobping` em um chat para testar.

## Comandos

| Comando | O que faz |
|---|---|
| `!cobmenu` | Lista os comandos |
| `!cobping` | Reage e responde |
| `!cobenv` | Mostra os dados da mensagem |
| `!cobgrupo` | Resumo do grupo |
| `!cobapi <ação> {json}` | Qualquer ação do catálogo (somente donos) |

## Criando um comando

```cobol
*> src/commands.cob: acrescente o nome em COMMAND-NAMES (ajuste o OCCURS e os limites
*> dos laços), um WHEN em RUN-COMMAND e o parágrafo.
WHEN "cobola" PERFORM HELLO

HELLO.
    CALL "PUT-TEXT" USING ANSWER-TEXT "Olá!"
    PERFORM REPLY.
```

Os recursos da Iris são chamadas do catálogo:

```cobol
MOVE 0 TO PR-LEN AN-LEN
CALL "PUT-TEXT" USING PARAMS '{"chatId":'
CALL "JSON-ENCODE" USING MSG-CHAT-TEXT ONE MSG-CHAT-LEN PARAMS
CALL "PUT-TEXT" USING PARAMS ',"presence":"composing"}'
CALL "PUT-TEXT" USING ACTION-NAME "presence"
PERFORM CALL-API
```

Ações, parâmetros e configuração: [docs/PARAMETROS.md](docs/PARAMETROS.md). Conexão: [docs/PROTOCOLO.md](docs/PROTOCOLO.md).

## Estrutura

```
src/moneta.cob      ponto de entrada
src/shared.cpy      estado compartilhado
src/config.cob      configuração
src/json.cob        JSON e textos de tamanho variável
src/iris.cob        HTTP/1.0, sessão e ações
src/events.cob      eventos Socket.IO e mensagem
src/commands.cob    comandos e despacho
src/update.cob      verificação de versão
src/system.c        sockets, ambiente e arquivos
settings/           configuração e catálogo de ações
docs/               referência
```

No Windows, use `build.cmd` e execute `moneta.exe`.

## Limitações

- Somente HTTP, sem TLS: use na mesma máquina da Iris ou atrás de um túnel.
- As mensagens são tratadas uma por vez.
- Buffers fixos: mensagens acima de 256 KB são ignoradas, e respostas acima de 4 MB derrubam a requisição.
- Chaves com escapes no JSON de parâmetros não são interpretadas.

## Segurança

Ações administrativas exigem `permissions.admin`; o shell no servidor da Iris exige `permissions.exec`. Ambas vêm desligadas. Fora de `localhost`, use HTTPS.

## Licença

MIT. Veja [LICENSE](LICENSE).
