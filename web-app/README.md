# Zoo IoT Web App (`heroku-zoo`)

A **Python Flask** web application built as the frontend and API companion for the **Zoo IoT** sensor monitoring project (originally deployed on Heroku).

> **Historical Note**: Built in 2020–2022 when Heroku offered free dynos. Preserved as a reference Flask + Procfile deployment.

## Architecture & Layout

```text
heroku-zoo/
├── app/               # Application routes, templates, and static assets
├── app.py             # Flask entry point
├── public/            # Public static files
├── Procfile           # Gunicorn process definition
├── app.json           # Platform deployment manifest
└── requirements.txt   # Python dependencies
```

## Running Locally

```bash
python3 -m venv .venv && source .venv/bin/activate
pip install -r requirements.txt
python app.py
```

## License

MIT — see [LICENSE](../LICENSE).
