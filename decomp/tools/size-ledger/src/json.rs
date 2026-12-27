//! Minimal JSON parser (std-only): objects, arrays, strings
//! with escapes, numbers, booleans, null. Just enough for the
//! ledger, the segment-build report and the driver's flat
//! output objects.

use std::collections::BTreeMap;
use std::fmt;

#[derive(Debug, Clone, PartialEq)]
pub enum Json {
    Null,
    Bool(bool),
    Int(i64),
    Float(f64),
    Str(String),
    Arr(Vec<Json>),
    Obj(BTreeMap<String, Json>),
}

impl Json {
    pub fn get(&self, key: &str) -> Option<&Json> {
        match self {
            Json::Obj(m) => m.get(key),
            _ => None,
        }
    }
    pub fn as_str(&self) -> Option<&str> {
        match self {
            Json::Str(s) => Some(s),
            _ => None,
        }
    }
    pub fn as_i64(&self) -> Option<i64> {
        match self {
            Json::Int(i) => Some(*i),
            Json::Float(f) => Some(*f as i64),
            _ => None,
        }
    }
    pub fn as_bool(&self) -> Option<bool> {
        match self {
            Json::Bool(b) => Some(*b),
            _ => None,
        }
    }
    pub fn as_f64(&self) -> Option<f64> {
        match self {
            Json::Int(i) => Some(*i as f64),
            Json::Float(f) => Some(*f),
            _ => None,
        }
    }
}

pub struct ParseErr(pub String);
impl fmt::Display for ParseErr {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        write!(f, "json parse error: {}", self.0)
    }
}

pub fn parse(text: &str) -> Result<Json, ParseErr> {
    let b = text.as_bytes();
    let mut p = Parser { b, i: 0 };
    p.ws();
    let v = p.value()?;
    p.ws();
    if p.i != b.len() {
        return Err(ParseErr(format!("trailing bytes at {}", p.i)));
    }
    Ok(v)
}

struct Parser<'a> {
    b: &'a [u8],
    i: usize,
}

impl<'a> Parser<'a> {
    fn ws(&mut self) {
        while self.i < self.b.len()
            && matches!(self.b[self.i], b' ' | b'\t' | b'\n' | b'\r')
        {
            self.i += 1;
        }
    }
    fn peek(&self) -> Result<u8, ParseErr> {
        self.b
            .get(self.i)
            .copied()
            .ok_or_else(|| ParseErr("unexpected end".into()))
    }
    fn value(&mut self) -> Result<Json, ParseErr> {
        match self.peek()? {
            b'{' => self.obj(),
            b'[' => self.arr(),
            b'"' => Ok(Json::Str(self.string()?)),
            b't' => self.lit("true", Json::Bool(true)),
            b'f' => self.lit("false", Json::Bool(false)),
            b'n' => self.lit("null", Json::Null),
            _ => self.number(),
        }
    }
    fn lit(&mut self, s: &str, v: Json) -> Result<Json, ParseErr> {
        if self.b[self.i..].starts_with(s.as_bytes()) {
            self.i += s.len();
            Ok(v)
        } else {
            Err(ParseErr(format!("bad literal at {}", self.i)))
        }
    }
    fn obj(&mut self) -> Result<Json, ParseErr> {
        self.i += 1;
        let mut m = BTreeMap::new();
        self.ws();
        if self.peek()? == b'}' {
            self.i += 1;
            return Ok(Json::Obj(m));
        }
        loop {
            self.ws();
            let k = self.string()?;
            self.ws();
            if self.peek()? != b':' {
                return Err(ParseErr(format!("expected ':' at {}", self.i)));
            }
            self.i += 1;
            self.ws();
            let v = self.value()?;
            m.insert(k, v);
            self.ws();
            match self.peek()? {
                b',' => self.i += 1,
                b'}' => {
                    self.i += 1;
                    return Ok(Json::Obj(m));
                }
                c => {
                    return Err(ParseErr(format!(
                        "expected ',' or '}}' at {}, got {}",
                        self.i, c as char
                    )))
                }
            }
        }
    }
    fn arr(&mut self) -> Result<Json, ParseErr> {
        self.i += 1;
        let mut v = Vec::new();
        self.ws();
        if self.peek()? == b']' {
            self.i += 1;
            return Ok(Json::Arr(v));
        }
        loop {
            self.ws();
            v.push(self.value()?);
            self.ws();
            match self.peek()? {
                b',' => self.i += 1,
                b']' => {
                    self.i += 1;
                    return Ok(Json::Arr(v));
                }
                c => {
                    return Err(ParseErr(format!(
                        "expected ',' or ']' at {}, got {}",
                        self.i, c as char
                    )))
                }
            }
        }
    }
    fn string(&mut self) -> Result<String, ParseErr> {
        if self.peek()? != b'"' {
            return Err(ParseErr(format!("expected string at {}", self.i)));
        }
        self.i += 1;
        let mut out = String::new();
        loop {
            let c = self.peek()?;
            self.i += 1;
            match c {
                b'"' => return Ok(out),
                b'\\' => {
                    let e = self.peek()?;
                    self.i += 1;
                    match e {
                        b'"' => out.push('"'),
                        b'\\' => out.push('\\'),
                        b'/' => out.push('/'),
                        b'b' => out.push('\u{0008}'),
                        b'f' => out.push('\u{000C}'),
                        b'n' => out.push('\n'),
                        b'r' => out.push('\r'),
                        b't' => out.push('\t'),
                        b'u' => {
                            let h = self.hex4()?;
                            if (0xD800..0xDC00).contains(&h) {
                                // high surrogate: expect \uXXXX low
                                if self.b[self.i..].starts_with(b"\\u") {
                                    self.i += 2;
                                    let lo = self.hex4()?;
                                    let cp = 0x10000u32
                                        + (((h as u32 - 0xD800) << 10)
                                            | (lo as u32 - 0xDC00));
                                    out.push(
                                        char::from_u32(cp)
                                            .unwrap_or('\u{FFFD}'),
                                    );
                                } else {
                                    out.push('\u{FFFD}');
                                }
                            } else {
                                out.push(
                                    char::from_u32(h as u32)
                                        .unwrap_or('\u{FFFD}'),
                                );
                            }
                        }
                        _ => {
                            return Err(ParseErr(format!(
                                "bad escape at {}",
                                self.i
                            )))
                        }
                    }
                }
                _ => {
                    // raw UTF-8 byte run up to the next quote/escape
                    let start = self.i - 1;
                    let mut j = start;
                    while j < self.b.len()
                        && self.b[j] != b'"'
                        && self.b[j] != b'\\'
                    {
                        j += 1;
                    }
                    out.push_str(
                        std::str::from_utf8(&self.b[start..j]).map_err(
                            |_| ParseErr("invalid utf-8 in string".into()),
                        )?,
                    );
                    self.i = j;
                }
            }
        }
    }
    fn hex4(&mut self) -> Result<u32, ParseErr> {
        if self.i + 4 > self.b.len() {
            return Err(ParseErr("short \\u escape".into()));
        }
        let s = std::str::from_utf8(&self.b[self.i..self.i + 4])
            .map_err(|_| ParseErr("bad \\u escape".into()))?;
        let v = u32::from_str_radix(s, 16)
            .map_err(|_| ParseErr("bad \\u escape".into()))?;
        self.i += 4;
        Ok(v)
    }
    fn number(&mut self) -> Result<Json, ParseErr> {
        let start = self.i;
        while self.i < self.b.len()
            && matches!(self.b[self.i], b'0'..=b'9' | b'-' | b'+' | b'.'
                       | b'e' | b'E')
        {
            self.i += 1;
        }
        let s = std::str::from_utf8(&self.b[start..self.i])
            .map_err(|_| ParseErr("bad number".into()))?;
        if s.contains(['.', 'e', 'E']) {
            s.parse::<f64>()
                .map(Json::Float)
                .map_err(|_| ParseErr(format!("bad number {s}")))
        } else {
            s.parse::<i64>()
                .map(Json::Int)
                .map_err(|_| ParseErr(format!("bad number {s}")))
        }
    }
}

/// Serialise a Json value compactly.
pub fn to_string(v: &Json) -> String {
    let mut s = String::new();
    write(v, &mut s);
    s
}

fn esc(s: &str, out: &mut String) {
    out.push('"');
    for c in s.chars() {
        match c {
            '"' => out.push_str("\\\""),
            '\\' => out.push_str("\\\\"),
            '\n' => out.push_str("\\n"),
            '\r' => out.push_str("\\r"),
            '\t' => out.push_str("\\t"),
            c if (c as u32) < 0x20 => {
                out.push_str(&format!("\\u{:04x}", c as u32))
            }
            c => out.push(c),
        }
    }
    out.push('"');
}

fn write(v: &Json, out: &mut String) {
    match v {
        Json::Null => out.push_str("null"),
        Json::Bool(b) => out.push_str(if *b { "true" } else { "false" }),
        Json::Int(i) => out.push_str(&i.to_string()),
        Json::Float(f) => out.push_str(&format!("{f}")),
        Json::Str(s) => esc(s, out),
        Json::Arr(a) => {
            out.push('[');
            for (i, x) in a.iter().enumerate() {
                if i > 0 {
                    out.push(',');
                }
                write(x, out);
            }
            out.push(']');
        }
        Json::Obj(m) => {
            out.push('{');
            for (i, (k, x)) in m.iter().enumerate() {
                if i > 0 {
                    out.push(',');
                }
                esc(k, out);
                out.push(':');
                write(x, out);
            }
            out.push('}');
        }
    }
}
