# Microshell

Un mini shell simplifié écrit en C qui permet l'exécution de commandes avec support des pipes et du chaînage de commandes.

## Description

Microshell est une implémentation minimaliste d'un shell Unix. Il permet d'exécuter des commandes système, de les enchaîner avec des pipes (`|`) ou des points-virgules (`;`), et inclut une commande intégrée `cd`.

## Fonctionnalités

### Commandes supportées
- **Exécution de commandes système** : Exécute n'importe quelle commande disponible via `execve`
- **Commande intégrée `cd`** : Changement de répertoire
- **Pipes (`|`)** : Redirige la sortie standard d'une commande vers l'entrée standard de la suivante
- **Séparateur (`;`)** : Exécute les commandes séquentiellement

### Gestion des processus
- Utilise `fork()` pour créer des processus enfants
- Utilise `pipe()` pour la communication inter-processus
- Attend la fin des processus avec `waitpid()`

## Compilation

```bash
gcc -Wall -Wextra -Werror microshell.c -o microshell
```

## Utilisation

```bash
./microshell [commande1] [args...] [séparateur] [commande2] [args...] ...
```

### Exemples

**Exécution simple :**
```bash
./microshell /bin/ls -l
```

**Enchaînement avec point-virgule :**
```bash
./microshell /bin/ls -l ";" /bin/echo "Done"
```

**Utilisation de pipes :**
```bash
./microshell /bin/ls "|" /usr/bin/grep microshell
```

**Combinaison de pipes et séparateurs :**
```bash
./microshell /bin/ls "|" /usr/bin/grep .c ";" /bin/echo "Fichiers C trouvés"
```

**Commande cd intégrée :**
```bash
./microshell cd /tmp ";" /bin/pwd
```

## Structure du code

### Types de données
- **`t_shell`** : Structure représentant une commande avec ses arguments et son mode d'exécution
  - `cmds` : Tableau de chaînes de caractères (commande et arguments)
  - `wait` : Indicateur pour savoir si on doit attendre la fin de l'exécution (1) ou utiliser un pipe (0)
  - `next` : Pointeur vers la commande suivante dans la liste chaînée

### Fonctions principales

- **`return_shell()`** : Parse les arguments et construit une liste chaînée de commandes
- **`execut_cmd()`** : Exécute la liste de commandes avec gestion des pipes et de l'attente
- **`ft_cd()`** : Implémentation de la commande intégrée `cd`
- **`ft_put_error()`** : Affiche les messages d'erreur sur stderr

## Gestion des erreurs

Le programme gère plusieurs types d'erreurs :
- **`error: cd: bad arguments`** : Arguments invalides pour la commande `cd`
- **`error: cd: cannot change directory to [path]`** : Impossible de changer vers le répertoire spécifié
- **`error: cannot execute [command]`** : Impossible d'exécuter la commande

## Limitations

- Pas de support des redirections (`>`, `<`, `>>`)
- Pas de gestion des variables d'environnement
- Pas de support des guillemets pour les arguments contenant des espaces
- Pas d'expansion de glob (`*`, `?`)
- Pas d'historique de commandes
- Nécessite des chemins absolus pour les commandes (ex: `/bin/ls` au lieu de `ls`)

## Notes techniques

- Les pipes et séparateurs doivent être des arguments séparés (espaces autour)
- La commande `cd` est la seule commande intégrée
- Les processus enfants sont créés pour toutes les commandes sauf `cd`
- Le shell attend la fin de toutes les commandes avant de se terminer

## Auteur

Projet éducatif pour comprendre le fonctionnement des shells Unix et la gestion des processus.

## Licence

Ce code est fourni à des fins éducatives.
