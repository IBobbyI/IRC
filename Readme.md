*This project has been created as part of the 42 curriculum by boschwie.*

# NetPractice 📡

## Description
NetPractice is an educational networking training tool that helps practice TCP/IP addressing, subnetting, routing and basic network configuration tasks. The goal is to complete a series of levels by configuring interfaces and routes so that simulated hosts can communicate. Each level produces an exported configuration file representing the solved topology.

## Instructions

### How to run training interface
	- Run the training interface:
	  - Download the zipped `net_practice.1.9.tgz` file
	  - (**IMPORTANT**) In Downloads, unzip `net_practice.1.9.tgz` and go into the `net_practice` folder.
	  - To start the training interface, run the following command : `./run.sh`
	  - Follow the on-screen prompts to load levels, configure interfaces, and add routes.
	- Export configurations:
	  - Use the interface's "Get Config" action to generate JSON configuration files for each completed level.

### Requirements
	  - Exported files must be named exactly: `level1.json`, `level2.json`, …, `level10.json`.
	  - All 10 (one per level) exported configuration files should be at the repository root before submission.
	  - Ensure exported files are valid JSON and reflect the solved network configurations.
	- Submission requirements:

## Resources
Networking concepts studied in this project:
- TCP/IP addressing (IPv4)
- Subnet masks and CIDR notation
- Default gateways and routing
- Routers and switches (logical behavior)
- OSI model layers (relevant layers for addressing and routing)

### References

* **Global Subnetting youtube videos (playlist)**
  [https://www.youtube.com/watch?v=5WfiTHiU4x8&list=PLIhvC56v63IKrRHh3gvZZBAGvsvOhwrRF](https://www.youtube.com/watch?v=5WfiTHiU4x8&list=PLIhvC56v63IKrRHh3gvZZBAGvsvOhwrRF)

* **Ionos Documentation**
  [https://www.ionos.fr/digitalguide/serveur/know-how/subnetting-comment-fonctionnent-les-sous-reseaux/#c122929](https://www.ionos.fr/digitalguide/serveur/know-how/subnetting-comment-fonctionnent-les-sous-reseaux/#c122929)

* **Geeksforgeeks Documentation**
  [https://www.geeksforgeeks.org/computer-networks/introduction-to-subnetting/](https://www.geeksforgeeks.org/computer-networks/introduction-to-subnetting/)

* **OSI Layers Documentation**
  [https://www.imperva.com/learn/application-security/osi-model/](https://www.imperva.com/learn/application-security/osi-model/)

* **NetPractice subject** (42 curriculum)

AI usage
- AI tools were used only as an educational support to:
  - Help organize tasks and plan the workload
  - Research subnetting concepts and references
  - Draft and improve the README and documentation
- All code implementations and configuration logic were written and adapted by the author (boschwie).

## Submission checklist
- [✅] All levels completed in the training interface.
- [✅] Exported files present at repository root: `level1.json` … `level10.json`.
- [✅] README.md included at root.

## Files in this repository
- level1.json — sample exported configuration for level 1
- level2.json
- level3.json
- level4.json
- level5.json
- level6.json
- level7.json
- level8.json
- level9.json
- level10.json
- Readme.md
