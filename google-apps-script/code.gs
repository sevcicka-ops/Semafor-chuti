// SEMAFOR CHUTÍ
// Serverová časť projektu – Google Apps Script
// Každý obed si zaslúži tvoj hlas!

// Doplň vlastný prístupový token.

const TOKEN = "DOPLN_VLASTNY_TOKEN";

// Prijatie hlasu z ESP32 cez HTTP GET
function doGet(e) {
  const p = e.parameter;

  const moznosti = [
    "chutilo",
    "priemerne",
    "nechutilo"
  ];

  const index = moznosti.indexOf(p.hlas);

  // Kontrola tokenu a platnosti hodnotenia
  if (p.token !== TOKEN || index === -1) {
    return ContentService.createTextOutput("CHYBA");
  }

  // Dátum, čas a tri stĺpce hodnotenia
  const riadok = [new Date(), "", "", ""];

  // Zapísanie hodnoty 1 do príslušného stĺpca
  riadok[index + 1] = 1;

  // Zápis hlasu do Google Sheets
  SpreadsheetApp.getActiveSpreadsheet()
    .getSheetByName("Hlasy")
    .appendRow(riadok);

  return ContentService.createTextOutput("OK");
}

// Vytvorenie denného prehľadu hlasovania
// Funkciu stačí spustiť manuálne raz
function pridajDni() {
  const zosit = SpreadsheetApp.getActiveSpreadsheet();

  let harok = zosit.getSheetByName("Po dňoch");

  if (harok) {
    zosit.deleteSheet(harok);
  }

  harok = zosit.insertSheet("Po dňoch");

  // Hlasy začínajú od riadka 3
  // Riadok 2 obsahuje celkové súčty
  harok.getRange("A1").setFormula(
    "=QUERY(Hlasy!A3:D, \"select toDate(A), sum(B), sum(C), sum(D) " +
    "where A is not null group by toDate(A) " +
    "label toDate(A) 'Dátum', sum(B) 'Chutilo', " +
    "sum(C) 'Priemerne', sum(D) 'Nechutilo'\", 0)"
  );

  // Formát dátumu
  harok.getRange("A2:A").setNumberFormat("dd.MM.yyyy");
}
