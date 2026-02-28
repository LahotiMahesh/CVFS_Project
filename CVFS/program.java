package com.example;

import java.io.IOException;
import java.io.PrintWriter;
import javax.servlet.ServletException;
import javax.servlet.annotation.WebServlet;
import javax.servlet.http.HttpServlet;
import javax.servlet.http.HttpServletRequest;
import javax.servlet.http.HttpServletResponse;

@WebServlet("/CalculatorServlet")
public class CalculatorServlet extends HttpServlet {

    @Override
    protected void doGet(HttpServletRequest request, HttpServletResponse response)
            throws ServletException, IOException {
        processRequest(request, response);
    }

    @Override
    protected void doPost(HttpServletRequest request, HttpServletResponse response)
            throws ServletException, IOException {
        processRequest(request, response);
    }

    private void processRequest(HttpServletRequest request, HttpServletResponse response)
            throws ServletException, IOException {

        response.setContentType("text/html;charset=UTF-8");
        PrintWriter out = response.getWriter();

        try {
            String num1 = request.getParameter("num1");
            String num2 = request.getParameter("num2");
            String operation = request.getParameter("operation");

            double result = 0;
            double n1 = Double.parseDouble(num1);
            double n2 = Double.parseDouble(num2);

            switch (operation) {
                case "add":
                    result = n1 + n2;
                    break;
                case "subtract":
                    result = n1 - n2;
                    break;
                case "multiply":
                    result = n1 * n2;
                    break;
                case "divide":
                    if (n2 != 0) {
                        result = n1 / n2;
                    } else {
                        out.println("<p>Error: Division by zero is not allowed.</p>");
                        out.println("<a href='index.jsp'>Back to Calculator</a>");
                        return;
                    }
                    break;
                default:
                    out.println("<p>Invalid operation.</p>");
                    out.println("<a href='index.jsp'>Back to Calculator</a>");
                    return;
            }

            out.println("<html>");
            out.println("<head><title>Calculation Result</title></head>");
            out.println("<body>");
            out.println("<h1>Result: " + result + "</h1>");
            out.println("<a href='index.jsp'>Back to Calculator</a>");
            out.println("</body>");
            out.println("</html>");

        } catch (NumberFormatException e) {
            out.println("<p>Error: Please enter valid numbers.</p>");
            out.println("<a href='index.jsp'>Back to Calculator</a>");
        } finally {
            out.close();
        }
    }
}
