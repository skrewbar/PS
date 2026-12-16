s = gets.chomp

open = 0
ans = 0

i = 0
while i < s.size
  c = s[i]

  if c == ')'
    open -= 1
    i += 1
    next
  end

  if i + 1 < s.size && s[i + 1] == ')'
    ans += open
    i += 2
    next
  end

  open += 1
  ans += 1
  i += 1
end

puts ans
