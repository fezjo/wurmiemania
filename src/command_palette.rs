//! Searchable in-game command palette (F12).
//!
//! The palette only owns the query and selection. Commands themselves are
//! supplied by the app so the list can stay small and context-specific.

pub const MAX_QUERY_CHARS: usize = 48;

#[derive(Clone, Copy)]
pub struct Item {
    pub title: &'static str,
    /// Extra words that help finding the command without showing them as
    /// clutter in the result row.
    pub keywords: &'static str,
}

pub struct CommandPalette {
    open: bool,
    query: String,
    selected: usize,
}

impl Default for CommandPalette {
    fn default() -> Self {
        Self::new()
    }
}

impl CommandPalette {
    pub fn new() -> Self {
        Self {
            open: false,
            query: String::new(),
            selected: 0,
        }
    }

    pub fn is_open(&self) -> bool {
        self.open
    }

    pub fn open(&mut self) {
        self.open = true;
        self.query.clear();
        self.selected = 0;
    }

    pub fn close(&mut self) {
        self.open = false;
    }

    pub fn query(&self) -> &str {
        &self.query
    }

    pub fn selected(&self) -> usize {
        self.selected
    }

    pub fn set_selected(&mut self, selected: usize) {
        self.selected = selected;
    }

    pub fn insert_char(&mut self, ch: char) {
        if ch.is_ascii_graphic() || ch == ' ' {
            if self.query.chars().count() < MAX_QUERY_CHARS {
                self.query.push(ch);
                self.selected = 0;
            }
        }
    }

    pub fn backspace(&mut self) {
        if self.query.pop().is_some() {
            self.selected = 0;
        }
    }

    pub fn clear_query(&mut self) {
        if !self.query.is_empty() {
            self.query.clear();
            self.selected = 0;
        }
    }

    pub fn move_selection(&mut self, delta: isize, count: usize) {
        if count == 0 {
            self.selected = 0;
        } else {
            let current = self.selected.min(count - 1) as isize;
            self.selected = (current + delta).rem_euclid(count as isize) as usize;
        }
    }

    pub fn clamp_selection(&mut self, count: usize) {
        self.selected = if count == 0 {
            0
        } else {
            self.selected.min(count - 1)
        };
    }
}

/// Filter and rank items for a query. Empty queries keep the supplied order,
/// except that the most recently used item is promoted to the top.
pub fn filter(query: &str, items: &[Item], recent: Option<usize>) -> Vec<usize> {
    let tokens: Vec<String> = query
        .split_whitespace()
        .map(|token| token.to_ascii_lowercase())
        .collect();

    if tokens.is_empty() {
        let mut result: Vec<usize> = (0..items.len()).collect();
        if let Some(index) = recent {
            if let Some(position) = result.iter().position(|&i| i == index) {
                result.remove(position);
                result.insert(0, index);
            }
        }
        return result;
    }

    let mut scored: Vec<(i32, usize)> = items
        .iter()
        .enumerate()
        .filter_map(|(index, item)| {
            let haystack = format!("{} {}", item.title, item.keywords).to_ascii_lowercase();
            let mut total = 0;
            for token in &tokens {
                total += fuzzy_score(&haystack, token)?;
            }
            // Prefer the shorter matching title when scores tie.
            total -= (item.title.chars().count() as i32) / 8;
            Some((total, index))
        })
        .collect();
    scored.sort_by(|a, b| b.0.cmp(&a.0).then(a.1.cmp(&b.1)));
    scored.into_iter().map(|(_, index)| index).collect()
}

/// Score a case-insensitive subsequence match. Returns `None` when the token
/// is not present in order. Consecutive characters and word starts score
/// higher, so "lz" finds "Latency zone" ahead of accidental scattered hits.
fn fuzzy_score(haystack: &str, needle: &str) -> Option<i32> {
    if needle.is_empty() {
        return Some(0);
    }
    let hay: Vec<char> = haystack.chars().collect();
    let mut cursor = 0usize;
    let mut score = 0i32;
    let mut last_match: Option<usize> = None;
    let mut first = true;

    for wanted in needle.chars() {
        let mut found = None;
        for pos in cursor..hay.len() {
            if hay[pos] == wanted {
                found = Some(pos);
                break;
            }
        }
        let pos = found?;
        score += 10;
        if first {
            score += if pos == 0 { 20 } else { 4 };
            first = false;
        }
        if let Some(prev) = last_match {
            if pos == prev + 1 {
                score += 25;
            } else {
                score -= (pos - prev - 1).min(12) as i32 * 2;
            }
        }
        if pos == 0 || !hay[pos - 1].is_alphanumeric() {
            score += 15;
        }
        last_match = Some(pos);
        cursor = pos + 1;
    }
    Some(score)
}

#[cfg(test)]
mod tests {
    use super::*;

    fn items() -> Vec<Item> {
        vec![
            Item {
                title: "Latency zone: off",
                keywords: "debug hide",
            },
            Item {
                title: "Latency zone: 10 ms",
                keywords: "debug delay",
            },
            Item {
                title: "Latency zone: 20 ms",
                keywords: "debug delay",
            },
            Item {
                title: "Latency zone: 50 ms",
                keywords: "debug delay",
            },
            Item {
                title: "Latency zone: 100 ms",
                keywords: "debug delay",
            },
            Item {
                title: "Latency zone: all",
                keywords: "debug delay",
            },
        ]
    }

    #[test]
    fn empty_query_keeps_order_and_promotes_recent() {
        let list = items();
        assert_eq!(filter("", &list, None), vec![0, 1, 2, 3, 4, 5]);
        assert_eq!(filter("", &list, Some(4)), vec![4, 0, 1, 2, 3, 5]);
    }

    #[test]
    fn fuzzy_subsequence_and_word_initials_match() {
        let list = items();
        let lz = filter("lz", &list, None);
        assert!(lz.contains(&4));
        let hundred = filter("lz100", &list, None);
        assert_eq!(hundred.first(), Some(&4));
    }

    #[test]
    fn tokens_may_appear_in_any_order() {
        let list = items();
        let matches = filter("50 zone", &list, None);
        assert_eq!(matches.first(), Some(&3));
    }

    #[test]
    fn non_matching_query_is_empty() {
        assert!(filter("zzzz", &items(), None).is_empty());
    }

    #[test]
    fn editing_and_selection_wrap() {
        let mut palette = CommandPalette::new();
        palette.open();
        for c in "lz 10".chars() {
            palette.insert_char(c);
        }
        assert_eq!(palette.query(), "lz 10");
        palette.backspace();
        assert_eq!(palette.query(), "lz 1");
        palette.move_selection(-1, 3);
        assert_eq!(palette.selected(), 2);
        palette.move_selection(1, 3);
        assert_eq!(palette.selected(), 0);
    }
}
