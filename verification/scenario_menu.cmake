# Pilote le menu de bout en bout : saisies, sauvegarde, redemarrage, erreurs.
file(REMOVE_RECURSE ${TRAVAIL})
file(MAKE_DIRECTORY ${TRAVAIL})
# Jeu de test propre au scenario : modifier exemple/ ne casse pas les resultats attendus.
file(WRITE ${TRAVAIL}/chambres.csv
    "batiment;numero;type;etat;occupants\n"
    "A;101;Double;Libre;\n"
    "A;102;Simple;Libre;\n"
    "A;103;Simple;Maintenance;\n"
    "B;201;Double;Libre;\n"
    "B;202;Simple;Libre;\n")

function(lancer saisies code_attendu attendu)
    file(WRITE ${TRAVAIL}/saisies.txt "${saisies}")
    execute_process(COMMAND ${MENU} --donnees ${TRAVAIL}
        INPUT_FILE ${TRAVAIL}/saisies.txt
        RESULT_VARIABLE code OUTPUT_VARIABLE sortie ERROR_VARIABLE erreurs)
    if(NOT code EQUAL code_attendu)
        message(FATAL_ERROR "code ${code} au lieu de ${code_attendu}\n${sortie}\n${erreurs}")
    endif()
    string(FIND "${sortie}${erreurs}" "${attendu}" position)
    if(position EQUAL -1)
        message(FATAL_ERROR "texte absent : ${attendu}\n${sortie}\n${erreurs}")
    endif()
endfunction()

# Depot, attribution, loyer, paiement partiel, sauvegarde.
lancer("2027\n1\n1\n-\ninf025019\n150\nO\n14\n1\no\n3\nChambre propre\n6\nINF025019\n2027\n1\n10000\n7\nINF025019\n2027\n1\n4000\n10\n0\n"
       0 "INF025019 -> chambre 102 (rang 1)")
# Redemarrage : l'attribution et le loyer sont retrouves ; une saisie fausse est redemandee.
lancer("2027\n2\nabc\n8\n2027\n1\n9\n2027\n1\n0\n" 0 "INF025019 : reste 6000")
lancer("2027\n2\n1\nINF025019\n1\nn\nn\n10\n1\nn\n0\no\n" 0 "est deja en attente ou loge")
# Sortie avec etat des lieux, sauvegarde, puis relecture des deux etats.
lancer("2027\n2\n4\nINF025019\n\nVitre cassee\n10\n0\n" 0 "Sortie enregistree")
lancer("2027\n3\n11\n0\n" 0 "Chambre propre")
lancer("2027\n3\n11\n0\n" 0 "Vitre cassee")
# Gestion du parc : ajout, sauvegarde, relecture, refus, suppression.
lancer("2027\n4\n12\n2\nC\n301\n2\n10\n0\n" 0 "Parc mis a jour")
lancer("2027\n4\n12\n1\n0\n" 0 "301 double 0/2")
lancer("2027\n4\n12\n2\nC\n301\n1\n0\n" 0 "deja utilise")
lancer("2027\n4\n12\n5\n301\n12\n1\n0\no\n" 0 "301 double 0/2 en maintenance")
lancer("2027\n4\n12\n3\n301\n12\n1\n0\no\n" 0 "2 batiment(s), 5 chambre(s)")
lancer("2027\n4\n12\n4\nZ\n0\n" 0 "Batiment inconnu")
# Le jeu d'exemple livre doit rester chargeable.
file(COPY ${SOURCE}/exemple/chambres.csv DESTINATION ${TRAVAIL}/exemple)
execute_process(COMMAND ${CMAKE_COMMAND} -E rm -f ${TRAVAIL}/attributions.csv
    ${TRAVAIL}/demandes.csv ${TRAVAIL}/loyers.csv ${TRAVAIL}/etats.csv)
file(COPY_FILE ${TRAVAIL}/exemple/chambres.csv ${TRAVAIL}/chambres.csv)
lancer("2027\n4\n0\n" 0 "Gestion des residences")
# Fin de saisie et fichier corrompu.
lancer("2027\n" 2 "Fin de saisie")
file(WRITE ${TRAVAIL}/chambres.csv
    "batiment;numero;type;etat;occupants\nA;101;Triple;Libre;\n")
lancer("2027\n1\n" 1 "ligne 2 : type inconnu")
file(WRITE ${TRAVAIL}/chambres.csv "n'importe quoi\n")
lancer("2027\n1\n" 1 "Fichier absent ou invalide")
