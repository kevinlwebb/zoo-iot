# Zoo IoT

A consolidated archive of the **Zoo IoT** enclosure monitoring and hardware automation project—combining the Flask web application, Jupyter data-helper utilities, and Raspberry Pi DC motor controller.

## Architecture & Layout

| Folder | Original Repo | Role |
| :--- | :--- | :--- |
| [`web-app/`](web-app/) | `heroku-zoo` | Python Flask web frontend & API (originally deployed on Heroku) |
| [`helper-notebooks/`](helper-notebooks/) | `Zoo-IoT-Helper` | Python helper functions & Jupyter notebooks (`zoo-functions.ipynb`) |
| [`dc-motor/`](dc-motor/) | `zoo-dc-motor` | C, C++, and Python DC motor control + test socket server |

## License

MIT — see [LICENSE](LICENSE).
