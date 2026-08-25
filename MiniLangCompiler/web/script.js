// ============================================
// SAMPLES
// ============================================
var samples = {
    sample1: 'BEGIN\nINT x;\nINT y;\nx = 10;\ny = x + 5;\nPRINT y;\nEND',
    sample2: 'BEGIN\nINT x;\nINT sum;\nx = 0;\nsum = 0;\nWHILE x < 10\n    sum = sum + x;\n    x = x + 1;\nENDWHILE\nPRINT sum;\nEND',
    error: 'BEGIN\nINT x;\nINT x;\ny = 10;\nx = 3.14;\nPRINT z;\nEND'
};

// ============================================
// FUNCTIONS
// ============================================
function loadSample(name) {
    var area = document.getElementById('code');
    if (area) {
        area.value = samples[name] || '';
    }
}

function clearOutput() {
    var out = document.getElementById('output');
    if (out) {
        out.innerHTML = '<span class="placeholder">💡 Write code and click Compile</span>';
    }
}

function compileCode() {
    var area = document.getElementById('code');
    var out = document.getElementById('output');

    if (!area || !out) {
        alert('Error: Elements not found!');
        return;
    }

    var code = area.value;

    if (!code.trim()) {
        out.innerHTML = '<div class="line error">❌ Error: Please write some code!</div>';
        return;
    }

    out.innerHTML = '<div class="line info">⏳ Compiling...</div>';

    setTimeout(function() {
        var result = compile(code);
        out.innerHTML = result;
    }, 300);
}

// ============================================
// MAIN COMPILER - FIXED PHASE 4
// ============================================
function compile(code) {
    var html = '';

    html += '<div class="line highlight">━━━ MINILANG COMPILER ━━━</div>';
    html += '<div class="line highlight">━━━━━━━━━━━━━━━━━━━━━━━━━━━</div>';

    // ========== PHASE 1: LEXICAL ANALYSIS ==========
    html += '<div class="line info">[1] LEXICAL ANALYSIS</div>';
    var tokens = tokenize(code);

    if (tokens.error) {
        html += '<div class="line error">   ❌ ' + tokens.error + '</div>';
        html += '<div class="line error">   [FAILED] Lexical analysis failed</div>';
        return html;
    }

    html += '<div class="line success">   ✅ [SUCCESS] ' + tokens.length + ' tokens generated</div>';
    html += '<div class="line info">   </div>';

    // ========== PHASE 2: SYNTAX ANALYSIS ==========
    html += '<div class="line info">[2] SYNTAX ANALYSIS</div>';
    var syntax = checkSyntax(code);

    if (syntax.error) {
        html += '<div class="line error">   ❌ ' + syntax.error + '</div>';
        html += '<div class="line error">   [FAILED] Syntax analysis failed</div>';
        return html;
    }

    html += '<div class="line success">   ✅ [SUCCESS] Parsing completed</div>';
    html += '<div class="line info">   </div>';

    // ========== PHASE 3: SEMANTIC ANALYSIS ==========
    html += '<div class="line info">[3] SEMANTIC ANALYSIS</div>';
    var semantic = checkSemantics(code);

    if (semantic.error) {
        html += '<div class="line error">   ❌ ' + semantic.error + '</div>';
        html += '<div class="line error">   [FAILED] Semantic analysis failed</div>';
        return html;
    }

    html += '<div class="line success">   ✅ [SUCCESS] Type checking passed</div>';
    html += '<div class="line info">   </div>';

    // ========== PHASE 4: SYMBOL TABLE - FIXED ==========
    html += '<div class="line info">[4] SYMBOL TABLE</div>';

    if (semantic.symbols && semantic.symbols.length > 0) {
        // Build HTML table
        html += '<table class="sym-table">';
        html += '<tr><th>Name</th><th>Type</th><th>Initialized</th><th>Address</th></tr>';
        
        for (var i = 0; i < semantic.symbols.length; i++) {
            var s = semantic.symbols[i];
            var initStatus = s.init === 'YES' ? '✅ YES' : '❌ NO';
            html += '<tr>';
            html += '<td><strong>' + s.name + '</strong></td>';
            html += '<td>' + s.type + '</td>';
            html += '<td>' + initStatus + '</td>';
            html += '<td>' + s.address + '</td>';
            html += '</tr>';
        }
        
        html += '</table>';
        html += '<div class="line code">   Total symbols: ' + semantic.symbols.length + '</div>';
    } else {
        html += '<div class="line code">   No symbols declared</div>';
    }

    html += '<div class="line info">   </div>';

    // ========== PHASE 5: THREE ADDRESS CODE ==========
    html += '<div class="line info">[5] THREE ADDRESS CODE</div>';
    var tac = generateTAC(code);

    if (tac && tac.length > 0 && tac[0] !== 'No operations') {
        for (var j = 0; j < tac.length; j++) {
            html += '<div class="line code">   ' + tac[j] + '</div>';
        }
    } else {
        html += '<div class="line code">   No operations generated</div>';
    }

    html += '<div class="line info">   </div>';

    // ========== PHASE 6: PSEUDO ASSEMBLY ==========
    html += '<div class="line info">[6] PSEUDO ASSEMBLY</div>';
    var assembly = generateAssembly(code);

    if (assembly && assembly.length > 0 && assembly[0] !== 'No assembly') {
        for (var k = 0; k < assembly.length; k++) {
            html += '<div class="line code">   ' + assembly[k] + '</div>';
        }
    } else {
        html += '<div class="line code">   No assembly generated</div>';
    }

    html += '<div class="line info">   </div>';

    // ========== SUCCESS ==========
    html += '<div class="line highlight">━━━━━━━━━━━━━━━━━━━━━━━━━━━</div>';
    html += '<div class="line success">✅ COMPILATION SUCCESSFUL!</div>';
    html += '<div class="line highlight">━━━━━━━━━━━━━━━━━━━━━━━━━━━</div>';

    return html;
}

// ============================================
// HELPER FUNCTIONS
// ============================================
function pad(str, len) {
    while (str.length < len) {
        str = str + ' ';
    }
    return str;
}

// ============================================
// TOKENIZER
// ============================================
function tokenize(code) {
    var keywords = ['BEGIN', 'END', 'INT', 'FLOAT', 'IF', 'ELSE', 'ENDIF',
        'WHILE', 'ENDWHILE', 'THEN', 'PRINT', 'READ'
    ];
    var tokens = [];
    var lines = code.split('\n');

    for (var lineIdx = 0; lineIdx < lines.length; lineIdx++) {
        var line = lines[lineIdx];
        var pos = 0;

        while (pos < line.length) {
            var ch = line[pos];

            // Skip whitespace
            if (ch === ' ' || ch === '\t') {
                pos++;
                continue;
            }

            // Skip comments
            if (ch === '#') {
                break;
            }

            // Strings
            if (ch === '"') {
                var str = '';
                pos++;
                while (pos < line.length && line[pos] !== '"') {
                    str += line[pos];
                    pos++;
                }
                if (pos < line.length && line[pos] === '"') {
                    pos++;
                    tokens.push({ type: 'STRING', value: '"' + str + '"' });
                } else {
                    return { error: 'Line ' + (lineIdx + 1) + ': Unterminated string' };
                }
                continue;
            }

            // Identifiers and keywords
            if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch === '_') {
                var ident = '';
                while (pos < line.length && ((line[pos] >= 'a' && line[pos] <= 'z') ||
                        (line[pos] >= 'A' && line[pos] <= 'Z') ||
                        (line[pos] >= '0' && line[pos] <= '9') ||
                        line[pos] === '_')) {
                    ident += line[pos];
                    pos++;
                }
                var isKeyword = false;
                for (var kw = 0; kw < keywords.length; kw++) {
                    if (keywords[kw] === ident) {
                        isKeyword = true;
                        break;
                    }
                }
                if (isKeyword) {
                    tokens.push({ type: 'KEYWORD', value: ident });
                } else {
                    tokens.push({ type: 'IDENTIFIER', value: ident });
                }
                continue;
            }

            // Numbers
            if (ch >= '0' && ch <= '9') {
                var num = '';
                var isFloat = false;
                while (pos < line.length && ((line[pos] >= '0' && line[pos] <= '9') || line[pos] === '.')) {
                    if (line[pos] === '.') {
                        if (isFloat) {
                            return { error: 'Line ' + (lineIdx + 1) + ': Invalid number format' };
                        }
                        isFloat = true;
                    }
                    num += line[pos];
                    pos++;
                }
                tokens.push({ type: isFloat ? 'FLOAT' : 'NUMBER', value: num });
                continue;
            }

            // Operators
            if (ch === '=') {
                if (pos + 1 < line.length && line[pos + 1] === '=') {
                    tokens.push({ type: 'OPERATOR', value: '==' });
                    pos += 2;
                } else {
                    tokens.push({ type: 'OPERATOR', value: '=' });
                    pos++;
                }
                continue;
            }

            if (ch === '!') {
                if (pos + 1 < line.length && line[pos + 1] === '=') {
                    tokens.push({ type: 'OPERATOR', value: '!=' });
                    pos += 2;
                } else {
                    return { error: 'Line ' + (lineIdx + 1) + ': Invalid character "!"' };
                }
                continue;
            }

            if (ch === '<') {
                if (pos + 1 < line.length && line[pos + 1] === '=') {
                    tokens.push({ type: 'OPERATOR', value: '<=' });
                    pos += 2;
                } else {
                    tokens.push({ type: 'OPERATOR', value: '<' });
                    pos++;
                }
                continue;
            }

            if (ch === '>') {
                if (pos + 1 < line.length && line[pos + 1] === '=') {
                    tokens.push({ type: 'OPERATOR', value: '>=' });
                    pos += 2;
                } else {
                    tokens.push({ type: 'OPERATOR', value: '>' });
                    pos++;
                }
                continue;
            }

            // Single characters
            if (ch === '+' || ch === '-' || ch === '*' || ch === '/') {
                tokens.push({ type: 'OPERATOR', value: ch });
                pos++;
                continue;
            }

            if (ch === '(' || ch === ')') {
                tokens.push({ type: 'PAREN', value: ch });
                pos++;
                continue;
            }

            if (ch === ';' || ch === ',') {
                tokens.push({ type: 'SYMBOL', value: ch });
                pos++;
                continue;
            }

            return { error: 'Line ' + (lineIdx + 1) + ': Invalid character "' + ch + '"' };
        }
    }

    return tokens;
}

// ============================================
// SYNTAX CHECK
// ============================================
function checkSyntax(code) {
    var lines = code.split('\n');
    var inBlock = false;
    var hasBegin = false;
    var hasEnd = false;

    for (var i = 0; i < lines.length; i++) {
        var line = lines[i].trim();
        if (!line) continue;

        if (line === 'BEGIN') {
            hasBegin = true;
            inBlock = true;
            continue;
        }

        if (line === 'END') {
            hasEnd = true;
            inBlock = false;
            continue;
        }

        if (inBlock && line.indexOf('=') !== -1 && line.indexOf('THEN') === -1 && line.lastIndexOf(';') !== line.length - 1) {
            return { error: 'Line ' + (i + 1) + ': Missing ";" after assignment' };
        }

        if (inBlock && (line.indexOf('INT ') === 0 || line.indexOf('FLOAT ') === 0) && line.lastIndexOf(';') !== line.length - 1) {
            return { error: 'Line ' + (i + 1) + ': Missing ";" after declaration' };
        }
    }

    if (!hasBegin) {
        return { error: 'Missing "BEGIN" at start of program' };
    }
    if (!hasEnd) {
        return { error: 'Missing "END" at end of program' };
    }

    return { error: null };
}

// ============================================
// SEMANTIC CHECK - FIXED
// ============================================
function checkSemantics(code) {
    var lines = code.split('\n');
    var symbols = [];
    var inBlock = false;
    var addressCounter = 1000;

    for (var i = 0; i < lines.length; i++) {
        var line = lines[i].trim();
        if (!line) continue;

        if (line === 'BEGIN') { inBlock = true; continue; }
        if (line === 'END') { inBlock = false; continue; }
        if (!inBlock) continue;

        // Check: INT declaration
        if (line.indexOf('INT ') === 0) {
            var name = line.replace('INT ', '').replace(';', '').trim();
            
            // Check duplicate
            var found = false;
            for (var s = 0; s < symbols.length; s++) {
                if (symbols[s].name === name) {
                    found = true;
                    break;
                }
            }
            if (found) {
                return { error: 'Line ' + (i + 1) + ': Variable "' + name + '" already declared' };
            }
            
            symbols.push({
                name: name,
                type: 'INT',
                init: 'NO',
                address: addressCounter
            });
            addressCounter += 4;
            continue;
        }

        // Check: FLOAT declaration
        if (line.indexOf('FLOAT ') === 0) {
            var name2 = line.replace('FLOAT ', '').replace(';', '').trim();
            
            var found2 = false;
            for (var s2 = 0; s2 < symbols.length; s2++) {
                if (symbols[s2].name === name2) {
                    found2 = true;
                    break;
                }
            }
            if (found2) {
                return { error: 'Line ' + (i + 1) + ': Variable "' + name2 + '" already declared' };
            }
            
            symbols.push({
                name: name2,
                type: 'FLOAT',
                init: 'NO',
                address: addressCounter
            });
            addressCounter += 4;
            continue;
        }

        // Check: Assignment
        if (line.indexOf('=') !== -1 && line.indexOf('THEN') === -1) {
            var varName = line.split('=')[0].trim();
            
            var found3 = false;
            for (var s3 = 0; s3 < symbols.length; s3++) {
                if (symbols[s3].name === varName) {
                    found3 = true;
                    symbols[s3].init = 'YES';
                    break;
                }
            }
            if (!found3) {
                return { error: 'Line ' + (i + 1) + ': Variable "' + varName + '" not declared' };
            }
            continue;
        }

        // Check: PRINT
        if (line.indexOf('PRINT') === 0) {
            var val = line.replace('PRINT', '').replace(';', '').trim();
            if (val.indexOf('"') === 0) {
                // String literal - skip
            } else if (val) {
                var found4 = false;
                for (var s4 = 0; s4 < symbols.length; s4++) {
                    if (symbols[s4].name === val) {
                        found4 = true;
                        break;
                    }
                }
                if (!found4) {
                    return { error: 'Line ' + (i + 1) + ': Variable "' + val + '" not declared' };
                }
            }
            continue;
        }
    }

    return { error: null, symbols: symbols };
}

// ============================================
// TAC GENERATOR
// ============================================
function generateTAC(code) {
    var lines = code.split('\n');
    var tac = [];
    var tempCount = 0;
    var inBlock = false;
    var isLoop = false;

    for (var i = 0; i < lines.length; i++) {
        var line = lines[i].trim();
        if (!line) continue;

        if (line === 'BEGIN') { inBlock = true; continue; }
        if (line === 'END') { inBlock = false; continue; }
        if (!inBlock) continue;

        // Assignment
        if (line.indexOf('=') !== -1 && line.indexOf('THEN') === -1) {
            var parts = line.split('=');
            var varName = parts[0].trim();
            var expr = parts[1].replace(';', '').trim();

            if (expr.indexOf('+') !== -1) {
                var ops = expr.split('+');
                var temp = 't' + tempCount++;
                tac.push(temp + ' = ' + ops[0].trim() + ' + ' + ops[1].trim());
                tac.push(varName + ' = ' + temp);
            } else if (expr.indexOf('*') !== -1) {
                var ops2 = expr.split('*');
                var temp2 = 't' + tempCount++;
                tac.push(temp2 + ' = ' + ops2[0].trim() + ' * ' + ops2[1].trim());
                tac.push(varName + ' = ' + temp2);
            } else if (expr.indexOf('/') !== -1) {
                var ops3 = expr.split('/');
                var temp3 = 't' + tempCount++;
                tac.push(temp3 + ' = ' + ops3[0].trim() + ' / ' + ops3[1].trim());
                tac.push(varName + ' = ' + temp3);
            } else if (expr.indexOf('-') !== -1) {
                var ops4 = expr.split('-');
                var temp4 = 't' + tempCount++;
                tac.push(temp4 + ' = ' + ops4[0].trim() + ' - ' + ops4[1].trim());
                tac.push(varName + ' = ' + temp4);
            } else {
                tac.push(varName + ' = ' + expr);
            }
            continue;
        }

        // PRINT
        if (line.indexOf('PRINT') === 0) {
            var val = line.replace('PRINT', '').replace(';', '').trim();
            tac.push('PRINT ' + val);
            continue;
        }

        // READ
        if (line.indexOf('READ') === 0) {
            var varName2 = line.replace('READ', '').replace(';', '').trim();
            tac.push('READ ' + varName2);
            continue;
        }

        // WHILE
        if (line.indexOf('WHILE') === 0) {
            var cond = line.replace('WHILE', '').trim();
            tac.push('WHILE ' + cond);
            isLoop = true;
            continue;
        }
        if (line === 'ENDWHILE') {
            tac.push('ENDWHILE');
            isLoop = false;
            continue;
        }

        // IF
        if (line.indexOf('IF') === 0) {
            var cond2 = line.replace('IF', '').replace('THEN', '').trim();
            tac.push('IF ' + cond2);
            continue;
        }
        if (line === 'ELSE') {
            tac.push('ELSE');
            continue;
        }
        if (line === 'ENDIF') {
            tac.push('ENDIF');
            continue;
        }
    }

    return tac.length ? tac : ['No operations'];
}

// ============================================
// ASSEMBLY GENERATOR
// ============================================
function generateAssembly(code) {
    var tac = generateTAC(code);
    if (tac[0] === 'No operations') return ['No assembly'];

    var assembly = [];

    for (var i = 0; i < tac.length; i++) {
        var line = tac[i];

        if (line.indexOf('=') !== -1) {
            var parts = line.split('=');
            var result = parts[0].trim();
            var expr = parts[1].trim();

            if (expr.indexOf('+') !== -1) {
                var ops = expr.split('+');
                assembly.push('LOAD ' + ops[0].trim());
                assembly.push('ADD ' + ops[1].trim());
                assembly.push('STORE ' + result);
            } else if (expr.indexOf('*') !== -1) {
                var ops2 = expr.split('*');
                assembly.push('LOAD ' + ops2[0].trim());
                assembly.push('MUL ' + ops2[1].trim());
                assembly.push('STORE ' + result);
            } else if (expr.indexOf('/') !== -1) {
                var ops3 = expr.split('/');
                assembly.push('LOAD ' + ops3[0].trim());
                assembly.push('DIV ' + ops3[1].trim());
                assembly.push('STORE ' + result);
            } else if (expr.indexOf('-') !== -1) {
                var ops4 = expr.split('-');
                assembly.push('LOAD ' + ops4[0].trim());
                assembly.push('SUB ' + ops4[1].trim());
                assembly.push('STORE ' + result);
            } else {
                assembly.push('LOAD ' + expr);
                assembly.push('STORE ' + result);
            }
        } else if (line.indexOf('PRINT') === 0) {
            var val = line.replace('PRINT', '').trim();
            assembly.push('PRINT ' + val);
        } else if (line.indexOf('READ') === 0) {
            var val2 = line.replace('READ', '').trim();
            assembly.push('READ ' + val2);
        } else if (line.indexOf('WHILE') === 0) {
            assembly.push('; WHILE ' + line.replace('WHILE', '').trim());
        } else if (line === 'ENDWHILE') {
            assembly.push('; ENDWHILE');
        } else if (line.indexOf('IF') === 0) {
            assembly.push('; IF ' + line.replace('IF', '').trim());
        } else if (line === 'ELSE') {
            assembly.push('; ELSE');
        } else if (line === 'ENDIF') {
            assembly.push('; ENDIF');
        }
    }

    return assembly.length ? assembly : ['No assembly'];
}

// Keyboard shortcut: Ctrl+Enter to compile
document.addEventListener('DOMContentLoaded', function() {
    var area = document.getElementById('code');
    if (area) {
        area.addEventListener('keydown', function(e) {
            if (e.key === 'Enter' && (e.ctrlKey || e.metaKey)) {
                compileCode();
            }
        });
    }
});