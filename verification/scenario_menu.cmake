# Pilote le menu de bout en bout : saisies, sauvegarde, redemarrage, erreurs.
file(REMOVE_RECURSE ${TRAVAIL})
file(MAKE_DIRECTORY ${TRAVAIL})
file(COPY ${SOURCE}/exemple/chambres.csv DESTINATION ${TRAVAIL})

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
# Fin de saisie et fichier corrompu.
lancer("2027\n" 2 "Fin de saisie")
file(WRITE ${TRAVAIL}/chambres.csv "n'importe quoi\n")
lancer("2027\n1\n" 1 "Fichier absent ou invalide")
