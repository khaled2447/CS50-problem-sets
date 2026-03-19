import os

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    stocks = db.execute("SELECT symbol, SUM(shares) from transactions where user_id = ? GROUP BY symbol", session["user_id"])
    cash = db.execute("SELECT cash from users where id = ?", session["user_id"])
    total = 0;
    for stock in stocks:
        price =  lookup(stock["symbol"])["price"]
        stock["price"] = price
        stock["totalforstock"] = price * stock["SUM(shares)"]
        total += price * stock["SUM(shares)"]
    print(stocks)
    return render_template("index.html",data=stocks, cash=round(cash[0]["cash"], 2), total = round(cash[0]["cash"]+total, 2))


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():

    if(request.method=="POST"):
        if not request.form.get("symbol"):
            return apology("symbol required", 400)

        symbol = lookup(request.form.get("symbol"))
        if symbol is None:
             return apology("symbol is invalid", 400)

        elif not request.form.get("shares"):
            return apology("Please input number of shares", 400)
        if(not request.form.get("shares").isdigit()):
            return apology("cannot buy fractions of a share", 400)
        count =  int(request.form.get("shares"))
        if(count<=0):
            return apology("Number of shares must be greater than 0", 400)



        user = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])
        cash = user[0]["cash"]
        if(symbol["price"]*count>cash):
            return apology("insufficient funds", 400)
        db.execute("INSERT into transactions (user_id, symbol, shares, price, type) values(?,?,?,?, 'buy')", session["user_id"], symbol["symbol"], count, symbol["price"])
        cash = cash-symbol["price"]*count
        db.execute("UPDATE users SET cash = ? WHERE id = ?", cash ,session["user_id"])
        return redirect("/")
    else:
        return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    stocks = db.execute("SELECT * from transactions where user_id = ?", session["user_id"])
    return render_template("history.html", data=stocks)


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 403)

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get("username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password", 403)

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""
    if(request.method=="POST"):
        symbol = lookup(request.form.get("symbol"))
        if symbol is None:
            return apology("Invalid symbol", 400)

        print(symbol)
        print("AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA")
        return render_template("quote.html", symbol=symbol)
    else:
        return render_template("quote.html")




@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    session.clear()

    if(request.method=="POST"):
        if not request.form.get("username"):
            return apology("username is required", 400)
        elif not request.form.get("password"):
            return apology("password is required", 400)
        elif not request.form.get("confirmation"):
            return apology("confirmation is required", 400)
        elif request.form.get("confirmation") != request.form.get("password"):
            return apology("passwords must match", 400)

        username = request.form.get("username")
        password = request.form.get("password")

        hashed = generate_password_hash(password, method='scrypt', salt_length=16)

        try:
            db.execute("INSERT into users (username, hash) values(?,?)", username, hashed)

        except:
            return apology("username already exists", 400)

        return render_template("register.html", message="Registration successful!")
    else:
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    if(request.method=="POST"):
        if not request.form.get("symbol"):
            return apology("symbol required", 400)

        symbol = lookup(request.form.get("symbol").upper())
        if symbol is None:
             return apology("symbol is invalid", 400)

        elif not request.form.get("shares"):
            return apology("Please input number of shares", 400)

        owned_shares = db.execute("SELECT symbol, SUM(shares) from transactions where user_id = ? AND symbol = ? GROUP BY symbol", session["user_id"], request.form.get("symbol").upper())[0]["SUM(shares)"]
        count =  int(request.form.get("shares"))
        if(count>owned_shares):
            return apology("You do not have the specified number of shares", 400)


        print(count)
        if(count<=0):
            return apology("Number of shares must be greater than 0", 400)

        user = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])
        cash = user[0]["cash"]

        db.execute("INSERT into transactions (user_id, symbol, shares, price,type) values(?,?,?,?,'sell')", session["user_id"], symbol["symbol"], -count, symbol["price"])
        cash = cash+symbol["price"]*count
        db.execute("UPDATE users SET cash = ? WHERE id = ?", cash ,session["user_id"])
        return redirect("/")
    else:
        stocks = db.execute("SELECT symbol FROM transactions WHERE user_id = ? GROUP BY symbol HAVING SUM(shares) > 0", session["user_id"])
        return render_template("sell.html", stocks=stocks)
