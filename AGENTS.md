# AGENTS.md

Regole specifiche per questo repository. Integrano le regole globali in
`~/.config/opencode/AGENTS.md`.

## Contesto del repository

- `main` e uno snapshot del port, senza la storia upstream completa.
- `feature/nesso-n1-1.19` contiene la storia upstream completa e il lavoro
  v1.19.0. I due branch possono non avere un merge-base comune.
- La release `v1.19.0` e i relativi asset sono pubblicati sul fork
  `chinderdelis/meshcore-arduino-nesso-n1`, non sul repository upstream.

## Storia Git e branch di default

- Prima di merge, rebase, reset, force-push o cambio del branch di default,
  verificare sempre:
  - `git status --short --branch`
  - `git merge-base <branch-a> <branch-b>`
  - `git rev-list --count <branch>`
- Se `git merge-base` non restituisce nulla, fermarsi e segnalare che le storie
  non sono correlate. Non usare `--allow-unrelated-histories` senza approvazione
  esplicita.
- Non eseguire force-push, `git reset --hard` o riscritture di `main` senza
  consenso esplicito.
- Per allineare `main` a una nuova versione, preferire un commit di snapshot
  rispetto a un merge di storie non correlate, salvo diversa indicazione.
- Dopo ogni modifica al branch di default, verificare che il contenuto remoto
  (README, workflow, versione) sia quello atteso.

## Comandi GitHub CLI

- In questa cartella `gh` senza `-R` puo risolvere su `meshcore-dev/MeshCore`
  perche `upstream` e il primo remote. Passare sempre il repository esplicito,
  ad esempio `-R chinderdelis/meshcore-arduino-nesso-n1`, oppure impostare il
  default con `gh repo set-default`.
- Non eseguire comandi `gh` di scrittura (release, issue, PR, commenti) senza
  aver verificato il repository di destinazione.

## Todo list

- Usare sempre `todowrite` per lavori con tre o piu passi.
- Mantenere esattamente un task `in_progress`; aggiornare gli stati in tempo
  reale.
- Segnare un task `completed` solo dopo aver verificato il risultato con un
  comando o un controllo reale.

## Coerenza release, README e default branch

- Dopo una release, controllare che README, tag e branch di default siano
  coerenti.
- Se il branch di default e uno snapshot e il branch di lavoro ha storia
  upstream separata, proporre uno snapshot update o un cambio di default branch,
  spiegando i tradeoff.
- Non spostare o ricreare un tag di release senza approvazione esplicita.

## File locali e sicurezza

- Non committare `NOTE.md`, `.wrangler/`, percorsi personali, indirizzi MAC,
  token, chiavi o credenziali.
- Non eseguire flashing, cancellazioni o operazioni distruttive senza consenso.
- Non installare nuove dipendenze senza averlo concordato.

## Prima di dichiarare il lavoro finito

- Rileggere i file modificati e controllare che i comandi documentati esistano.
- Eseguire `git status` e verificare che non ci siano file indesiderati in
  staging.
- Non fidarsi dei riepiloghi della sessione: verificare lo stato reale con
  `git log`, `git status` e, se serve, `gh`/`curl`.
