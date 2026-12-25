Enter the filename index.html and type the following program:


<html>
<body>
    <h1>Hello DevOps!</h1>
    <p>Trivy Security Testing</p>
</body>
</html>
-----------------------------------------------------------------------------------
  Click Add file → Create new file.
Enter the filename:


.github/workflows/trivy.yml

Type the following YAML program:





name: Trivy Security Scan

on: [push, pull_request]

jobs:

  checkout:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4

  scan:
    needs: checkout
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4

      - name: Trivy Scan
        uses: aquasecurity/trivy-action@v0.36.0
        with:
          scan-type: fs
          scan-ref: .
          format: json
          output: trivy-report.json
          exit-code: '0'

      - uses: actions/upload-artifact@v4
        with:
          name: trivy-report
          path: trivy-report.json

  report:
    needs: scan
    runs-on: ubuntu-latest
    steps:
      - uses: actions/download-artifact@v4
        with:
          name: trivy-report

      - name: Display Report
        run: cat trivy-report.json

      - uses: actions/upload-artifact@v4
        with:
          name: Security-Report
          path: trivy-report.json
