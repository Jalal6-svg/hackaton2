import { useState } from "react";
import { Shield, FileText } from "lucide-react";

function App() {
  const [isAnalyzing, setIsAnalyzing] = useState(false);
  const [scanHistory, setScanHistory] = useState([]);
  const [currentResult, setCurrentResult] = useState(null);

  // --- AI vs Human heuristics ---
  function detectAIorHuman(text) {
    const punctuationCount = (text.match(/[.,!?;]/g) || []).length;
    const spaceRatio = text.split(" ").length / text.length;
    const avgSentenceLength =
      text.split(/[.!?]/).filter(Boolean).reduce((a, s) => a + s.length, 0) /
      text.split(/[.!?]/).filter(Boolean).length;

    return punctuationCount > 10 && avgSentenceLength > 50 && spaceRatio < 0.2
      ? "AI"
      : "Human";
  }

  function detectCodeAIorHuman(code) {
    const lines = code.split("\n");
    const indentConsistency =
      lines.filter((line) => line.startsWith("  ") || line.startsWith("\t"))
        .length / lines.length;
    const commentCount = (code.match(/\/\//g) || []).length;

    return indentConsistency > 0.7 && commentCount > 2 ? "AI" : "Human";
  }

  // --- Plagiarism simulation ---
  function checkPlagiarism(content) {
    return Math.floor(Math.random() * 50); // simulate % 0-50
  }

  // --- Handle analyze ---
  async function handleAnalyze(fileContent, type) {
    setIsAnalyzing(true);

    let aiDetection =
      type === "text" ? detectAIorHuman(fileContent) : detectCodeAIorHuman(fileContent);
    const plagiarismScore = checkPlagiarism(fileContent);

    let finalLabel;
    if (aiDetection === "AI") finalLabel = "AI-generated";
    else if (plagiarismScore > 30) finalLabel = "Plagiarized";
    else finalLabel = "Human-written";

    const result = {
      id: Date.now(),
      content: fileContent,
      type,
      aiDetection,
      plagiarismScore,
      finalLabel,
    };

    setScanHistory([result, ...scanHistory]);
    setCurrentResult(result);
    setIsAnalyzing(false);
  }

  return (
    <div className="min-h-screen bg-gradient-to-br from-blue-50 via-white to-purple-50">
      <div className="container mx-auto px-4 py-8 max-w-7xl">
        {/* Header */}
        <div className="mb-8">
          <div className="flex items-center gap-3 mb-2">
            <div className="p-2 bg-blue-600 rounded-lg">
              <Shield className="w-8 h-8 text-white" />
            </div>
            <h1 className="text-blue-900 text-2xl font-bold">
              Academic Integrity Analyzer
            </h1>
          </div>
          <p className="text-gray-600">
            AI-powered detection system for student assignments and code
          </p>
        </div>

        {/* Main Content */}
        <div className="grid grid-cols-1 lg:grid-cols-3 gap-6">
          {/* Left Panel */}
          <div className="lg:col-span-1 space-y-6">
            <UploadSection onAnalyze={handleAnalyze} isAnalyzing={isAnalyzing} />
            <HistoryPanel
              history={scanHistory}
              onSelectScan={setCurrentResult}
              currentScanId={currentResult?.id}
            />
          </div>

          {/* Right Panel */}
          <div className="lg:col-span-2">
            {isAnalyzing ? (
              <div className="bg-white rounded-xl shadow-lg p-12 text-center">
                <div className="inline-flex items-center justify-center w-16 h-16 bg-blue-100 rounded-full mb-4 animate-pulse">
                  <FileText className="w-8 h-8 text-blue-600" />
                </div>
                <h3 className="text-gray-900 mb-2">Analyzing Assignment...</h3>
                <p className="text-gray-600">
                  Running AI detection and plagiarism checks
                </p>
              </div>
            ) : currentResult ? (
              <AnalysisResults result={currentResult} />
            ) : (
              <div className="bg-white rounded-xl shadow-lg p-12 text-center">
                <div className="inline-flex items-center justify-center w-16 h-16 bg-gray-100 rounded-full mb-4">
                  <FileText className="w-8 h-8 text-gray-400" />
                </div>
                <h3 className="text-gray-900 mb-2">No Analysis Yet</h3>
                <p className="text-gray-600">
                  Upload a student assignment or code to begin analysis
                </p>
              </div>
            )}
          </div>
        </div>
      </div>
    </div>
  );
}

// --- Upload Component ---
function UploadSection({ onAnalyze, isAnalyzing }) {
  const [text, setText] = useState("");
  const [type, setType] = useState("text");
  const [fileName, setFileName] = useState("");

  const handleFileUpload = (e) => {
    const file = e.target.files[0];
    if (!file) return;
    setFileName(file.name);
    const reader = new FileReader();
    reader.onload = () => {
      setText(reader.result);
    };
    reader.readAsText(file);
  };

  const handleSubmit = () => {
    if (!text.trim()) return;
    onAnalyze(text, type);
    setText("");
    setFileName("");
  };

  return (
    <div className="bg-white rounded-xl shadow-lg p-6 space-y-3">
      <h2 className="text-lg font-semibold">Upload Assignment</h2>

      <select
        className="border rounded p-2 w-full"
        value={type}
        onChange={(e) => setType(e.target.value)}
      >
        <option value="text">Text</option>
        <option value="code">Code</option>
      </select>

      <input
        type="file"
        accept=".txt,.js,.py,.java,.cpp"
        className="border rounded p-2 w-full"
        onChange={handleFileUpload}
      />
      {fileName && <p className="text-gray-600">Loaded file: {fileName}</p>}

      <textarea
        rows={6}
        className="border rounded p-2 w-full"
        placeholder="Or paste text/code here..."
        value={text}
        onChange={(e) => setText(e.target.value)}
      />

      <button
        className="bg-blue-600 text-white px-4 py-2 rounded hover:bg-blue-700 w-full"
        onClick={handleSubmit}
        disabled={isAnalyzing}
      >
        Analyze
      </button>
    </div>
  );
}

// --- History Panel ---
function HistoryPanel({ history, onSelectScan, currentScanId }) {
  return (
    <div className="bg-white rounded-xl shadow-lg p-6">
      <h2 className="text-lg font-semibold mb-2">Scan History</h2>
      {history.length === 0 ? (
        <p className="text-gray-500">No previous scans</p>
      ) : (
        <ul className="space-y-1">
          {history.map((scan) => (
            <li key={scan.id}>
              <button
                className={`w-full text-left p-2 rounded hover:bg-gray-100 ${
                  scan.id === currentScanId ? "bg-gray-200 font-semibold" : ""
                }`}
                onClick={() => onSelectScan(scan)}
              >
                {scan.type === "text" ? "Text" : "Code"} Scan - {scan.id}
              </button>
            </li>
          ))}
        </ul>
      )}
    </div>
  );
}

// --- Analysis Results ---
function AnalysisResults({ result }) {
  const labelColor =
    result.finalLabel === "AI-generated"
      ? "text-red-600"
      : result.finalLabel === "Plagiarized"
      ? "text-orange-600"
      : "text-green-600";

  return (
    <div className="bg-white rounded-xl shadow-lg p-6 space-y-2">
      <h2 className="text-lg font-semibold">Analysis Result</h2>

      <p>
        <strong>Type:</strong> {result.type === "text" ? "Text" : "Code"}
      </p>
      <p>
        <strong>AI Detection:</strong>{" "}
        <span
          className={`font-semibold ${
            result.aiDetection === "AI" ? "text-red-600" : "text-green-600"
          }`}
        >
          {result.aiDetection}
        </span>
      </p>
      <p>
        <strong>Plagiarism Score:</strong>{" "}
        <span
          className={`font-semibold ${
            result.plagiarismScore > 30 ? "text-orange-600" : "text-green-600"
          }`}
        >
          {result.plagiarismScore}%
        </span>
      </p>
      <p>
        <strong>Final Assessment:</strong>{" "}
        <span className={`font-bold ${labelColor}`}>{result.finalLabel}</span>
      </p>

      <div className="mt-4 bg-gray-100 p-2 rounded max-h-64 overflow-auto">
        <pre>{result.content}</pre>
      </div>
    </div>
  );
}

export default App;
