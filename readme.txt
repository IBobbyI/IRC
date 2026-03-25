
Classe Server: 
private: 
    int _port;   stock le port saisie en parametre sur lequel le serveur va se lier.
    int _serverFd;    stocke le fd du socket du server.
    int _idxFd;         index permettant d'allouer les different clients et de savoir le nombre de client connecter.
    std::vector<pollfd> _fds;    vecteurs contenants tout les fd client connecter + le server.
    std::vector<Client> _clientTab;  vecteur contennant tout les objets client creer lors d'une connection entrante.