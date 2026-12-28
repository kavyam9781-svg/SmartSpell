#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

// Trie Node
struct TrieNode {
    unordered_map<char, TrieNode*> child;
    bool end = false;
};

TrieNode* root = new TrieNode();

// Word dictionary and frequency
unordered_map<string, int> frequency = {
    {"apple",30}, {"application",24}, {"apply",20},
    {"apricot",12}, {"banana",28}, {"bank",18},
    {"basket",10}, {"book",25}, {"computer",35},
    {"compile",14}, {"compiler",16}, {"coding",22},
    {"college",19}, {"database",17}, {"developer",15},
    {"education",21}, {"hello",32}, {"help",27},
    {"healthy",13}, {"internet",26}, {"program",29},
    {"programming",31}, {"project",23}, {"python",20},
    {"science",18}, {"security",16}, {"student",33},
    {"technology",24}, {"university",14}, {"website",19},
    {"algorithm",25}, {"analysis",20}, {"artificial",18},
    {"backtracking",12}, {"dynamic",22}, {"function",19},
    {"graph",16}, {"network",24}, {"software",30},
    {"structure",21}, {"system",27}, {"variable",14},

    // Additional words (default frequency 10)
    {"able",10}, {"about",10}, {"above",10}, {"accept",10}, {"access",10},
    {"account",10}, {"action",10}, {"active",10}, {"add",10}, {"address",10},
    {"admin",10}, {"advance",10}, {"after",10}, {"again",10}, {"age",10},
    {"agent",10}, {"agree",10}, {"air",10}, {"allow",10}, {"almost",10},
    {"alone",10}, {"also",10}, {"always",10}, {"amount",10}, {"animal",10},
    {"answer",10}, {"appear",10}, {"area",10}, {"argue",10}, {"arm",10},
    {"around",10}, {"arrive",10}, {"art",10}, {"ask",10}, {"assignment",10},
    {"attack",10}, {"attend",10}, {"back",10}, {"bad",10}, {"bag",10},
    {"ball",10}, {"base",10}, {"battery",10}, {"beautiful",10}, {"because",10},
    {"become",10}, {"before",10}, {"begin",10}, {"behind",10}, {"believe",10},
    {"benefit",10}, {"best",10}, {"better",10}, {"between",10}, {"big",10},
    {"bird",10}, {"black",10}, {"blood",10}, {"blue",10}, {"board",10},
    {"body",10}, {"born",10}, {"both",10}, {"box",10}, {"boy",10},
    {"break",10}, {"bring",10}, {"brother",10}, {"budget",10}, {"build",10},
    {"business",10}, {"button",10}, {"buy",10}, {"cable",10}, {"call",10},
    {"camera",10}, {"campus",10}, {"can",10}, {"capital",10}, {"car",10},
    {"card",10}, {"care",10}, {"carry",10}, {"case",10}, {"cat",10},
    {"catch",10}, {"cause",10}, {"cell",10}, {"center",10}, {"central",10},
    {"century",10}, {"certain",10}, {"chair",10}, {"challenge",10}, {"chance",10},
    {"change",10}, {"chapter",10}, {"character",10}, {"chart",10}, {"check",10},
    {"child",10}, {"choice",10}, {"choose",10}, {"city",10}, {"class",10},
    {"clear",10}, {"client",10}, {"close",10}, {"cloud",10}, {"code",10},
    {"cold",10}, {"collect",10}, {"color",10}, {"column",10}, {"come",10},
    {"command",10}, {"common",10}, {"company",10}, {"compare",10}, {"complete",10},
    {"complexity",10}, {"concept",10}, {"condition",10}, {"connect",10}, {"consider",10},
    {"contain",10}, {"content",10}, {"continue",10}, {"control",10}, {"copy",10},
    {"correct",10}, {"cost",10}, {"could",10}, {"count",10}, {"country",10},
    {"course",10}, {"cover",10}, {"create",10}, {"culture",10}, {"current",10},
    {"customer",10}, {"cut",10}, {"cycle",10}, {"dark",10}, {"data",10},
    {"date",10}, {"day",10}, {"deal",10}, {"death",10}, {"decide",10},
    {"decision",10}, {"deep",10}, {"degree",10}, {"delete",10}, {"deliver",10},
    {"demand",10}, {"design",10}, {"desktop",10}, {"detail",10}, {"develop",10},
    {"device",10}, {"differ",10}, {"digital",10}, {"direct",10}, {"discover",10},
    {"discuss",10}, {"disk",10}, {"display",10}, {"distance",10}, {"divide",10},
    {"document",10}, {"door",10}, {"down",10}, {"download",10}, {"draw",10},
    {"dream",10}, {"drive",10}, {"drop",10}, {"during",10}, {"each",10},
    {"early",10}, {"earth",10}, {"east",10}, {"easy",10}, {"eat",10},
    {"economy",10}, {"edge",10}, {"effect",10}, {"effort",10}, {"eight",10},
    {"either",10}, {"election",10}, {"electric",10}, {"element",10}, {"else",10},
    {"email",10}, {"employee",10}, {"empty",10}, {"end",10}, {"energy",10},
    {"engine",10}, {"engineer",10}, {"enjoy",10}, {"enough",10}, {"enter",10},
    {"entire",10}, {"environment",10}, {"equal",10}, {"error",10}, {"especially",10},
    {"establish",10}, {"even",10}, {"evening",10}, {"event",10}, {"ever",10},
    {"every",10}, {"evidence",10}, {"exactly",10}, {"exam",10}, {"example",10},
    {"execute",10}, {"exist",10}, {"expect",10}, {"experience",10}, {"expert",10},
    {"explain",10}, {"face",10}, {"fact",10}, {"factor",10}, {"fail",10},
    {"fall",10}, {"family",10}, {"far",10}, {"fast",10}, {"father",10},
    {"fear",10}, {"feature",10}, {"feel",10}, {"field",10}, {"fight",10},
    {"figure",10}, {"file",10}, {"fill",10}, {"film",10}, {"final",10},
    {"finance",10}, {"find",10}, {"fine",10}, {"finger",10}, {"finish",10},
    {"fire",10}, {"firm",10}, {"first",10}, {"fish",10}, {"five",10},
    {"floor",10}, {"fly",10}, {"focus",10}, {"folder",10}, {"follow",10},
    {"food",10}, {"foot",10}, {"force",10}, {"foreign",10}, {"forget",10},
    {"form",10}, {"format",10}, {"forward",10}, {"four",10}, {"free",10},
    {"friend",10}, {"from",10}, {"front",10}, {"full",10}, {"fund",10},
    {"future",10}, {"game",10}, {"garden",10}, {"gas",10}, {"general",10},
    {"generation",10}, {"get",10}, {"girl",10}, {"give",10}, {"glass",10},
    {"goal",10}, {"good",10}, {"government",10}, {"great",10}, {"green",10},
    {"ground",10}, {"group",10}, {"grow",10}, {"growth",10}, {"guess",10},
    {"gun",10}, {"hair",10}, {"half",10}, {"hand",10}, {"hang",10},
    {"happen",10}, {"happy",10}, {"hard",10}, {"hardware",10}, {"have",10},
    {"head",10}, {"hear",10}, {"heart",10}, {"heat",10}, {"heavy",10},
    {"height",10}, {"here",10}, {"high",10}, {"history",10}, {"hit",10},
    {"hold",10}, {"home",10}, {"hope",10}, {"hospital",10}, {"hot",10},
    {"hotel",10}, {"hour",10}, {"house",10}, {"how",10}, {"however",10},
    {"huge",10}, {"human",10}, {"hundred",10}, {"husband",10}, {"idea",10},
    {"identify",10}, {"image",10}, {"imagine",10}, {"impact",10}, {"important",10},
    {"improve",10}, {"include",10}, {"increase",10}, {"indeed",10}, {"index",10},
    {"indicate",10}, {"individual",10}, {"industry",10}, {"information",10}, {"input",10},
    {"inside",10}, {"install",10}, {"instead",10}, {"institution",10}, {"interest",10},
    {"interface",10}, {"interview",10}, {"into",10}, {"invest",10}, {"involve",10},
    {"issue",10}, {"item",10}, {"join",10}, {"journey",10}, {"just",10},
    {"keep",10}, {"key",10}, {"keyboard",10}, {"kid",10}, {"kind",10},
    {"kitchen",10}, {"know",10}, {"knowledge",10}, {"land",10}, {"language",10},
    {"laptop",10}, {"large",10}, {"last",10}, {"late",10}, {"later",10},
    {"laugh",10}, {"law",10}, {"lawyer",10}, {"lay",10}, {"lead",10},
    {"leader",10}, {"learn",10}, {"least",10}, {"leave",10}, {"left",10},
    {"leg",10}, {"legal",10}, {"less",10}, {"lesson",10}, {"letter",10},
    {"level",10}, {"library",10}, {"license",10}, {"life",10}, {"light",10},
    {"like",10}, {"likely",10}, {"limit",10}, {"line",10}, {"link",10},
    {"list",10}, {"listen",10}, {"little",10}, {"live",10}, {"local",10},
    {"logic",10}, {"long",10}, {"look",10}, {"lose",10}, {"loss",10},
    {"lot",10}, {"love",10}, {"low",10}, {"machine",10}, {"magazine",10},
    {"main",10}, {"maintain",10}, {"major",10}, {"make",10}, {"manage",10},
    {"manager",10}, {"many",10}, {"market",10}, {"marriage",10}, {"material",10},
    {"matrix",10}, {"matter",10}, {"maybe",10}, {"mean",10}, {"measure",10},
    {"media",10}, {"medical",10}, {"meet",10}, {"meeting",10}, {"member",10},
    {"memory",10}, {"mention",10}, {"message",10}, {"method",10}, {"middle",10},
    {"might",10}, {"military",10}, {"million",10}, {"mind",10}, {"minute",10},
    {"miss",10}, {"mission",10}, {"mobile",10}, {"model",10}, {"modern",10},
    {"module",10}, {"moment",10}, {"money",10}, {"monitor",10}, {"month",10},
    {"more",10}, {"morning",10}, {"most",10}, {"mother",10}, {"mouse",10},
    {"mouth",10}, {"move",10}, {"movement",10}, {"movie",10}, {"much",10},
    {"music",10}, {"must",10}, {"name",10}, {"nation",10}, {"national",10},
    {"natural",10}, {"nature",10}, {"near",10}, {"nearly",10}, {"necessary",10},
    {"need",10}, {"never",10}, {"new",10}, {"news",10}, {"newspaper",10},
    {"next",10}, {"nice",10}, {"night",10}, {"node",10}, {"none",10},
    {"north",10}, {"not",10}, {"note",10}, {"nothing",10}, {"notice",10},
    {"now",10}, {"number",10}, {"object",10}, {"occur",10}, {"off",10},
    {"offer",10}, {"office",10}, {"officer",10}, {"official",10}, {"often",10},
    {"oil",10}, {"old",10}, {"once",10}, {"one",10}, {"online",10},
    {"only",10}, {"onto",10}, {"open",10}, {"operation",10}, {"opportunity",10},
    {"option",10}, {"order",10}, {"organization",10}, {"other",10}, {"our",10},
    {"out",10}, {"output",10}, {"outside",10}, {"over",10}, {"own",10},
    {"owner",10}, {"package",10}, {"page",10}, {"pain",10}, {"painting",10},
    {"paper",10}, {"parent",10}, {"part",10}, {"participant",10}, {"particular",10},
    {"partner",10}, {"party",10}, {"pass",10}, {"password",10}, {"past",10},
    {"patient",10}, {"pattern",10}, {"pay",10}, {"peace",10}, {"people",10},
    {"per",10}, {"perform",10}, {"performance",10}, {"perhaps",10}, {"period",10},
    {"person",10}, {"phone",10}, {"physical",10}, {"pick",10}, {"picture",10},
    {"piece",10}, {"place",10}, {"plan",10}, {"plant",10}, {"play",10},
    {"player",10}, {"point",10}, {"police",10}, {"policy",10}, {"political",10},
    {"poor",10}, {"popular",10}, {"population",10}, {"position",10}, {"positive",10},
    {"possible",10}, {"post",10}, {"power",10}, {"practice",10}, {"prepare",10},
    {"present",10}, {"president",10}, {"pressure",10}, {"pretty",10}, {"prevent",10},
    {"price",10}, {"print",10}, {"private",10}, {"probably",10}, {"problem",10},
    {"process",10}, {"produce",10}, {"product",10}, {"professional",10}, {"professor",10},
    {"property",10}, {"protect",10}, {"prove",10}, {"provide",10}, {"public",10},
    {"pull",10}, {"purpose",10}, {"push",10}, {"put",10}, {"quality",10},
    {"query",10}, {"question",10}, {"queue",10}, {"quick",10}, {"quickly",10},
    {"quiet",10}, {"quite",10}, {"race",10}, {"radio",10}, {"raise",10},
    {"range",10}, {"rate",10}, {"rather",10}, {"reach",10}, {"read",10},
    {"ready",10}, {"real",10}, {"reality",10}, {"realize",10}, {"really",10},
    {"reason",10}, {"receive",10}, {"recent",10}, {"recognize",10}, {"record",10},
    {"recursion",10}, {"red",10}, {"reduce",10}, {"reflect",10}, {"region",10},
    {"relate",10}, {"relationship",10}, {"religious",10}, {"remain",10}, {"remember",10},
    {"remove",10}, {"report",10}, {"represent",10}, {"require",10}, {"research",10},
    {"resource",10}, {"respond",10}, {"response",10}, {"rest",10}, {"result",10},
    {"return",10}, {"reveal",10}, {"rich",10}, {"right",10}, {"rise",10},
    {"risk",10}, {"road",10}, {"rock",10}, {"role",10}, {"room",10},
    {"rule",10}, {"run",10}, {"safe",10}, {"same",10}, {"save",10},
    {"say",10}, {"scene",10}, {"school",10}, {"scientist",10}, {"score",10},
    {"screen",10}, {"sea",10}, {"search",10}, {"season",10}, {"seat",10},
    {"second",10}, {"section",10}, {"see",10}, {"seek",10}, {"seem",10},
    {"sell",10}, {"send",10}, {"senior",10}, {"sense",10}, {"series",10},
    {"serious",10}, {"serve",10}, {"server",10}, {"service",10}, {"set",10},
    {"seven",10}, {"several",10}, {"shake",10}, {"share",10}, {"she",10},
    {"shoot",10}, {"short",10}, {"shot",10}, {"should",10}, {"shoulder",10},
    {"show",10}, {"side",10}, {"sign",10}, {"significant",10}, {"similar",10},
    {"simple",10}, {"simply",10}, {"since",10}, {"sing",10}, {"single",10},
    {"sister",10}, {"sit",10}, {"site",10}, {"situation",10}, {"six",10},
    {"size",10}, {"skill",10}, {"skin",10}, {"small",10}, {"smile",10},
    {"social",10}, {"society",10}, {"soldier",10}, {"some",10}, {"somebody",10},
    {"someone",10}, {"something",10}, {"sometimes",10}, {"son",10}, {"song",10},
    {"soon",10}, {"sort",10}, {"sound",10}, {"source",10}, {"south",10},
    {"space",10}, {"speak",10}, {"special",10}, {"specific",10}, {"speech",10},
    {"spend",10}, {"sport",10}, {"spring",10}, {"staff",10}, {"stage",10},
    {"stand",10}, {"standard",10}, {"star",10}, {"start",10}, {"state",10},
    {"statement",10}, {"station",10}, {"stay",10}, {"step",10}, {"still",10},
    {"stock",10}, {"stop",10}, {"storage",10}, {"store",10}, {"story",10},
    {"strategy",10}, {"street",10}, {"strong",10}, {"study",10}, {"stuff",10},
    {"style",10}, {"subject",10}, {"success",10}, {"successful",10}, {"such",10},
    {"suddenly",10}, {"suffer",10}, {"suggest",10}, {"summer",10}, {"support",10},
    {"sure",10}, {"surface",10}, {"table",10}, {"take",10}, {"talk",10},
    {"task",10}, {"tax",10}, {"teach",10}, {"teacher",10}, {"team",10},
    {"television",10}, {"tell",10}, {"ten",10}, {"tend",10}, {"term",10},
    {"test",10}, {"than",10}, {"thank",10}, {"that",10}, {"their",10},
    {"them",10}, {"themselves",10}, {"then",10}, {"theory",10}, {"there",10},
    {"these",10}, {"they",10}, {"thing",10}, {"think",10}, {"third",10},
    {"this",10}, {"those",10}, {"though",10}, {"thought",10}, {"thousand",10},
    {"threat",10}, {"three",10}, {"through",10}, {"throughout",10}, {"throw",10},
    {"thus",10}, {"time",10}, {"today",10}, {"together",10}, {"tonight",10},
    {"too",10}, {"top",10}, {"total",10}, {"tough",10}, {"toward",10},
    {"town",10}, {"trade",10}, {"traditional",10}, {"training",10}, {"travel",10},
    {"treat",10}, {"treatment",10}, {"tree",10}, {"trial",10}, {"trip",10},
    {"trouble",10}, {"true",10}, {"truth",10}, {"try",10}, {"turn",10},
    {"type",10}, {"under",10}, {"understand",10}, {"unit",10}, {"until",10},
    {"up",10}, {"upload",10}, {"upon",10}, {"use",10}, {"user",10},
    {"usually",10}, {"value",10}, {"various",10}, {"very",10}, {"victim",10},
    {"video",10}, {"view",10}, {"violence",10}, {"visit",10}, {"voice",10},
    {"vote",10}, {"wait",10}, {"walk",10}, {"wall",10}, {"want",10},
    {"war",10}, {"watch",10}, {"water",10}, {"way",10}, {"weapon",10},
    {"wear",10}, {"web",10}, {"week",10}, {"weight",10}, {"well",10},
    {"west",10}, {"western",10}, {"what",10}, {"whatever",10}, {"when",10},
    {"where",10}, {"whether",10}, {"which",10}, {"while",10}, {"white",10},
    {"who",10}, {"whole",10}, {"whom",10}, {"whose",10}, {"why",10},
    {"wide",10}, {"wife",10}, {"will",10}, {"win",10}, {"wind",10},
    {"window",10}, {"wish",10}, {"with",10}, {"within",10}, {"without",10},
    {"woman",10}, {"wonder",10}, {"word",10}, {"work",10}, {"worker",10},
    {"world",10}, {"worry",10}, {"would",10}, {"write",10}, {"writer",10},
    {"wrong",10}, {"yard",10}, {"yeah",10}, {"year",10}, {"yes",10},
    {"yet",10}, {"you",10}, {"young",10}, {"your",10}, {"yourself",10},
    {"zero",10}, {"zone",10}
};

// Separate Trie for sentences
TrieNode* phraseRoot = new TrieNode();

vector<string> phrases = {
    "book a ticket", "book my appointment", "book student record",
    "i am a student", "i am learning programming", "i love coding",
    "how are you", "how can i help you", "hello how are you",
    "what is your name", "thank you so much", "good morning everyone",
    "computer science and engineering", "design and analysis of algorithms"
};

// Insert word into Trie
void insertWord(string word, TrieNode* start = root) {
    TrieNode* node = start;

    for (char c : word) {
        if (!node->child.count(c))
            node->child[c] = new TrieNode();

        node = node->child[c];
    }

    node->end = true;
}

// Backtracking: collect Trie words
void collect(TrieNode* node, string& current,
             vector<string>& words) {

    if (node->end)
        words.push_back(current);

    for (auto& p : node->child) {
        current.push_back(p.first);

        collect(p.second, current, words);

        current.pop_back();
    }
}

// Dynamic Programming: Edit Distance
int editDistance(string a, string b) {
    int m = a.size(), n = b.size();

    vector<vector<int>> dp(m + 1,
                           vector<int>(n + 1));

    for (int i = 0; i <= m; i++)
        dp[i][0] = i;

    for (int j = 0; j <= n; j++)
        dp[0][j] = j;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {

            dp[i][j] = min({
                dp[i-1][j] + 1,
                dp[i][j-1] + 1,
                dp[i-1][j-1] +
                (a[i-1] == b[j-1] ? 0 : 1)
            });
        }
    }

    return dp[m][n];
}

// Greedy: Select best spelling suggestion
string greedySuggestion(string query,
                        vector<string>& words) {

    string best = "";
    int minDistance = 1000;

    for (string word : words) {
        int d = editDistance(query, word);

        if (d < minDistance ||
           (d == minDistance &&
            (best == "" ||
             frequency[word] > frequency[best]))) {

            minDistance = d;
            best = word;
        }
    }

    return best;
}

// Compare words for sorting
bool comesBefore(string a, string b,
                 string query, string mode) {

    if (mode == "autocomplete")
        return frequency[a] > frequency[b];

    int da = editDistance(query, a);
    int db = editDistance(query, b);

    if (da != db)
        return da < db;

    return frequency[a] > frequency[b];
}

// Merge function
void merge(vector<string>& words, int left,
           int mid, int right,
           string query, string mode) {

    vector<string> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {

        if (comesBefore(words[i], words[j],
                        query, mode))
            temp.push_back(words[i++]);
        else
            temp.push_back(words[j++]);
    }

    while (i <= mid)
        temp.push_back(words[i++]);

    while (j <= right)
        temp.push_back(words[j++]);

    for (int k = 0; k < temp.size(); k++)
        words[left + k] = temp[k];
}

// Divide and Conquer: Merge Sort
void mergeSort(vector<string>& words,
               int left, int right,
               string query, string mode) {

    if (left >= right)
        return;

    int mid = (left + right) / 2;

    mergeSort(words, left, mid, query, mode);
    mergeSort(words, mid + 1, right, query, mode);

    merge(words, left, mid, right, query, mode);
}

// Main function
int main() {

    // Build Trie
    for (auto& p : frequency)
        insertWord(p.first);

    for (auto& s : phrases)
        insertWord(s, phraseRoot);

    string mode, query;

    getline(cin, mode);
    getline(cin, query);

    vector<string> words;

    if (mode == "autocomplete") {

        // Returns true if the Trie has words starting with prefix
        auto search = [&](TrieNode* node, string prefix) {
            for (char c : prefix) {
                if (!node->child.count(c))
                    return false;
                node = node->child[c];
            }
            collect(node, prefix, words);
            return true;
        };

        // Match sentences, and also words when only one word
        // is typed or no sentence matches
        if (!search(phraseRoot, query) || query.find(' ') == string::npos)
            search(root, query.substr(query.find_last_of(' ') + 1));

    }
    else {

        for (auto& p : frequency) {

            if (editDistance(query, p.first) <= 3)
                words.push_back(p.first);
        }
    }

    // Sort using Merge Sort
    if (!words.empty()) {
        mergeSort(words, 0, words.size() - 1,
                  query, mode);
    }

    // Apply Greedy selection for spelling
    if (mode != "autocomplete" && !words.empty()) {

        string best = greedySuggestion(query, words);

        auto it = find(words.begin(), words.end(), best);

        if (it != words.end())
            rotate(words.begin(), it, it + 1);
    }

        if (mode != "autocomplete" && words.size() > 5)
        words.resize(5);

    // Display JSON output
    cout << "[";

    for (int i = 0; i < words.size(); i++) {

        if (i > 0)
            cout << ",";

        cout << "\"" << words[i] << "\"";
    }

    cout << "]";

    return 0;
}