#pragma once

class DemandeLogement;
class PolitiqueAttribution;

// Ordre de classement des demandes (règles de l'enseignant).
// Renvoie vrai si la demande a passe strictement avant la demande b. Ordre :
//   1. score le plus élevé ; puis, à score égal :
//   2. meilleure situation sociale ;
//   3. plus grande distance ;
//   4. dépôt le plus ancien (numéro de dépôt le plus petit) ;
//   5. matricule par ordre croissant.
// Le critère 5 est différent d'une demande à l'autre : l'ordre est total et déterministe.
// [Le numéro de dépôt tient lieu de date de dépôt : il est attribué par le service, jamais par
// l'horloge.]
[[nodiscard]] bool passeAvant(const DemandeLogement& a, const DemandeLogement& b,
                              const PolitiqueAttribution& politique);
