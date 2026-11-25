# FSM review — handoff

Branch: `feature/22`. Done so far: Auto (`a2855c0`), MedidorCombustible (`0d7765f`), Motor (`018a3c4`).

## Setup on another machine

```bash
git fetch
git checkout feature/22
git pull
```

Open `documentacion/TPO.umf` in the UMF tool fresh from disk; never save over it from an older open copy.

## Prompt for a new Claude Code session

> We're reviewing the FSMs in `documentacion/TPO.umf` one at a time, on branch `feature/22`, and documenting each one in `documentacion/templateTPO_grupo1_R2001_2026.md` (section 3.2). Auto, MedidorCombustible and Motor are done. Read the FSM 1–3 sections of the spec first, because they hold the conventions and the interface between machines. Next: review `TransmisionCaja` (`maquina3`) the same way: show the current transitions, list the problems against the spec (section "Transmisión") and against the other machines, propose a fix, and wait for my decisions before editing. Rules from earlier reviews:
>
> - **Names:** `s_` event, `e_<name>` timer expiry, `m_` action, `t_<name>_<time>_<unit>` timer start, and `t_<name>_<time>_stop` timer stop (generated automatically by the tool). UPPERCASE names are variables.
> - **Shutdown:** only Auto turns the car on and off (`m_arrancar()` / `m_apagar()`, signal `s_autoEnMarcha`). Other machines only stop their own outputs and report conditions through `s_errorDetectado` plus `CODIGOFALLA` (first fault wins).
> - **Selector:** `m_apagar()` puts it back to N, its buttons do nothing while the car is off, and starting requires N.
> - **Order of checks in each state:** fault first, then shutdown, then normal transitions.
> - **Docs:** each machine gets tables of events, actions and variables, written in Spanish like the rest of the doc.
> - **Editing `TPO.umf`:** keep the file valid XML, renumber the `ev`/`acc`/`var` lists with no gaps, and remove names nothing uses.
> - **Git:** commit in Spanish, and only when I ask.

## Pending

- **TransmisionCaja review.** It still uses separate `s_primeraVelocidad`…`s_cuartaVelocidad` events, while shifting in D is automatic by rpm; that is the expected main issue.
- **Diagrams:** tidy the arrows in the UMF tool and re-export `02_fsm_general.png`, `03_fsm_tanque_combustible.png` and `04_fsm_secuencia_combustion.png`; `05_fsm_transmision_caja.png` after the gearbox review.
- Delete this file once the review is finished.
